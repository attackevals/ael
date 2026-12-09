#!/usr/bin/env python3

import os
import re
import sys
from typing import Any, Dict, List, Optional, Tuple
from urllib.parse import quote

import yaml

Config = Dict[str, str]
TaskSummary = Tuple[str, Optional[str]]

# Verified Ansible compatibility redirects. Keep resolution explicit so generating
# documentation does not require Ansible or infer a module's owning collection.
MODULE_REDIRECTS = {
    "ansible.builtin.win_reboot": "ansible.windows.win_reboot",
    "ansible.builtin.win_shell": "ansible.windows.win_shell",
    "ansible.builtin.xml": "community.general.xml",
}

# Task directives are not module names, even when their values contain dots.
TASK_KEYWORDS = set(
    """
    name action local_action args async poll become become_exe become_flags
    become_method become_user changed_when check_mode collections connection
    debugger delay delegate_facts delegate_to diff environment failed_when
    ignore_errors ignore_unreachable loop loop_control module_defaults no_log
    notify port register remote_user retries run_once tags throttle timeout until
    vars when any_errors_fatal block rescue always listen
""".split(),
)


class DocumentationError(Exception):
    """An input could not be read or parsed for documentation."""


def read_text(path: str) -> str:
    try:
        with open(path, "r", encoding="utf-8") as f:
            return f.read()
    except (OSError, UnicodeError) as error:
        raise DocumentationError(f"{path}: cannot read file ({type(error).__name__})") from None


def load_yaml(path: str) -> Any:
    try:
        return yaml.safe_load(read_text(path))
    except yaml.YAMLError as error:
        mark = getattr(error, "problem_mark", None)
        location = f" at line {mark.line + 1}" if mark is not None else ""
        raise DocumentationError(f"{path}: invalid YAML{location} ({type(error).__name__})") from None


def raise_walk_error(error: OSError) -> None:
    raise error


def load_config(config_path: str = "ansible-docs-config.yml") -> Config:
    config = load_yaml(config_path)
    if not isinstance(config, dict):
        raise DocumentationError(f"{config_path}: expected a configuration mapping")
    required = {"ansible_root", "playbook_dir", "reusable_task_dir", "output_file"}
    missing = required - config.keys()
    if missing:
        raise DocumentationError(f"{config_path}: missing config keys: {', '.join(sorted(missing))}")
    for key in sorted(required):
        if not isinstance(config[key], str) or not config[key].strip():
            raise DocumentationError(f"{config_path}: {key} must be a nonempty path string")
    return config


def extract_required_vars(task_file: str) -> List[str]:
    vars_ = []
    lines = read_text(task_file).splitlines()
    for i, line in enumerate(lines):
        if line.strip().lower().startswith("# required variables:"):
            for j in range(i + 1, len(lines)):
                match = re.match(r"#\s*-\s*(\S+)", lines[j])
                if match:
                    vars_.append(match.group(1).rstrip(":"))
                elif lines[j].strip() and not lines[j].strip().startswith("#"):
                    break
            break
    return vars_


def get_task_summaries(path: str) -> List[TaskSummary]:
    return summarize_entries(load_yaml(path))


def summarize_entries(entries: Any) -> List[TaskSummary]:
    """Read plays and task lists without executing or expanding references."""
    summaries = []
    if not isinstance(entries, list):
        return summaries
    for entry in entries:
        if not isinstance(entry, dict):
            continue
        if "hosts" in entry:
            summaries.extend(summarize_entries(entry.get("pre_tasks")))
            for role in entry.get("roles", []) or []:
                role_name = role.get("role", role.get("name")) if isinstance(role, dict) else role
                if role_name:
                    summaries.append((f"Role: {role_name}", None))
            summaries.extend(summarize_entries(entry.get("tasks")))
            summaries.extend(summarize_entries(entry.get("post_tasks")))
            handlers = summarize_entries(entry.get("handlers"))
            summaries.extend((f"Handler: {name}", module) for name, module in handlers)
        elif any(key in entry for key in ("block", "rescue", "always")):
            for key in ("block", "rescue", "always"):
                summaries.extend(summarize_entries(entry.get(key)))
        else:
            module = next(
                (key for key in entry if key not in TASK_KEYWORDS and not key.startswith("with_")),
                None,
            )
            action = entry.get("action", entry.get("local_action"))
            if action:
                module = action.get("module") if isinstance(action, dict) else str(action).split()[0]
            if not module:
                continue
            name = entry.get("name")
            if not name:
                target = entry.get(module)
                if module.split(".")[-1] in {
                    "import_playbook",
                    "import_tasks",
                    "include_tasks",
                    "import_role",
                    "include_role",
                }:
                    if isinstance(target, dict):
                        target = target.get("file", target.get("name"))
                    name = f"{module}: {target}"
                else:
                    name = module
            summaries.append((str(name), module))
    return summaries


def fqcn_link(fqcn: Optional[str]) -> str:
    if not fqcn:
        return "—"
    target = MODULE_REDIRECTS.get(fqcn, fqcn)
    parts = target.split(".")
    if len(parts) != 3:
        return fqcn
    base_url = "https://docs.ansible.com/projects/ansible/latest/collections"
    link = f"[{target}]({base_url}/{parts[0]}/{parts[1]}/{parts[2]}_module.html)"
    return f"{fqcn} → {link}" if target != fqcn else link


def summarize_role_files(role_path: str, folder: str, output_dir: str) -> List[Dict[str, Any]]:
    files = []
    folder_path = os.path.join(role_path, folder)
    if not os.path.exists(folder_path):
        return files
    for directory, subdirs, filenames in os.walk(folder_path, onerror=raise_walk_error):
        subdirs[:] = sorted(d for d in subdirs if not d.startswith("."))
        for fname in sorted(filenames):
            if not fname.endswith((".yml", ".yaml")) or fname in {"index.yml", "index.yaml"}:
                continue
            path = os.path.join(directory, fname)
            files.append(
                {
                    "file": os.path.relpath(path, role_path).replace(os.sep, "/"),
                    "link": quote(os.path.relpath(path, output_dir).replace(os.sep, "/"), safe="/"),
                    "tasks": get_task_summaries(path),
                },
            )
    return sorted(files, key=lambda entry: entry["file"])


def summarize_roles(ansible_root: str, output_file: Optional[str] = None) -> List[Dict[str, Any]]:
    roles_dir = os.path.join(ansible_root, "roles")
    output_dir = (os.path.dirname(output_file) or ".") if output_file is not None else ansible_root
    summaries = []

    if not os.path.isdir(roles_dir):
        return summaries

    for role in sorted(os.listdir(roles_dir)):
        role_path = os.path.join(roles_dir, role)
        if not os.path.isdir(role_path):
            continue
        summary = {"name": role, "vars": [], "task_files": [], "handler_files": []}
        for var_src in ["defaults", "vars"]:
            var_file = os.path.join(role_path, var_src, "main.yml")
            if os.path.exists(var_file):
                data = load_yaml(var_file)
                if isinstance(data, dict):
                    summary["vars"].extend(data.keys())
        summary["task_files"] = summarize_role_files(role_path, "tasks", output_dir)
        summary["handler_files"] = summarize_role_files(role_path, "handlers", output_dir)
        summaries.append(summary)
    return summaries


def summarize_playbooks(ansible_root: str, playbook_dir: str) -> List[Dict[str, Any]]:
    playbooks = []
    full_path = os.path.join(ansible_root, playbook_dir)
    if not os.path.isdir(full_path):
        return playbooks
    for directory, subdirs, filenames in os.walk(full_path, onerror=raise_walk_error):
        if directory == full_path:
            subdirs[:] = sorted(d for d in subdirs if d in {"core", "scenario", "tasks"})
        else:
            subdirs[:] = sorted(d for d in subdirs if d not in {"files", "library"} and not d.startswith("."))
        for fname in sorted(filenames):
            if fname.endswith((".yml", ".yaml")) and fname not in {"index.yml", "index.yaml"}:
                fpath = os.path.join(directory, fname)
                name = os.path.relpath(fpath, full_path).replace(os.sep, "/")
                playbooks.append({"name": name, "tasks": get_task_summaries(fpath)})
    playbooks.sort(key=lambda playbook: playbook["name"])
    return playbooks


def summarize_reusable_tasks(ansible_root: str, task_dir: str) -> List[Dict[str, Any]]:
    reusable = []
    full_path = os.path.join(ansible_root, task_dir)
    if not os.path.isdir(full_path):
        return reusable
    for fname in sorted(os.listdir(full_path)):
        if fname.endswith(".yml"):
            fpath = os.path.join(full_path, fname)
            reusable.append(
                {
                    "file": fname,
                    "vars": extract_required_vars(fpath),
                    "tasks": get_task_summaries(fpath),
                },
            )
    return reusable


def generate_markdown(
    roles: List[Dict[str, Any]],
    playbooks: List[Dict[str, Any]],
    reusable_tasks: List[Dict[str, Any]],
) -> str:
    def cell(value: str) -> str:
        return " ".join(value.splitlines()).replace("|", "\\|")

    lines = ["# Ansible Documentation", ""]

    lines.append("## Table of Contents")
    lines.append("- [Roles](#roles)")
    lines.append("- [Playbooks](#playbooks)")
    lines.append("- [Reusable Tasks](#reusable-tasks)")
    lines.append("\n---\n")

    lines.append(
        "An arrow indicates that Ansible redirects the module name used in the source to the linked canonical module.",
    )
    lines.append("")

    lines.append("## Roles")
    lines.append(
        "\nFiles are summarized independently. Conditions determine which tasks run, "
        "and notifications determine which handlers run. Imports and includes are listed as references.",
    )
    for r in roles:
        lines.append(f"\n### `{r['name']}`")
        for heading, key, label in (("Tasks", "task_files", "Task"), ("Handlers", "handler_files", "Handler")):
            files = r[key]
            if not files:
                if key == "task_files":
                    lines.append("\n_No task files._")
                continue
            lines.append(f"\n#### {heading}")
            for source in files:
                lines.append(f"\n##### [`{source['file']}`]({source['link']})\n")
                lines.append(f"| {label} Name | Module | Variables |")
                lines.append("|-----------|--------|-----------|")
                if not source["tasks"]:
                    lines.append(f"| _No {heading.lower()}_ | | |")
                for name, fqcn in source["tasks"]:
                    var_str = ", ".join(r["vars"]) if r["vars"] else ""
                    lines.append(f"| {cell(name)} | {fqcn_link(fqcn)} | {var_str} |")

    lines.append("\n## Playbooks")
    for pb in playbooks:
        lines.append(f"\n### `{pb['name']}`\n")
        lines.append("| Task Name | Module |")
        lines.append("|-----------|--------|")
        if not pb["tasks"]:
            lines.append("| _No tasks_ | |")
        for name, fqcn in pb["tasks"]:
            lines.append(f"| {cell(name)} | {fqcn_link(fqcn)} |")

    lines.append("\n## Reusable Tasks")
    for t in reusable_tasks:
        lines.append(f"\n### `{t['file']}`")
        if t["vars"]:
            lines.append(
                f"**Required Variables:** `{', '.join(t['vars'])}`\n",
            )
        lines.append("| Task Name | Module |")
        lines.append("|-----------|--------|")
        if not t["tasks"]:
            lines.append("| _No tasks_ | |")
        for name, fqcn in t["tasks"]:
            lines.append(f"| {cell(name)} | {fqcn_link(fqcn)} |")

    return "\n".join(lines)


def main() -> None:
    config = load_config()
    roles = summarize_roles(config["ansible_root"], config["output_file"])
    playbooks = summarize_playbooks(config["ansible_root"], config["playbook_dir"])
    reusable = summarize_reusable_tasks(
        config["ansible_root"],
        config["reusable_task_dir"],
    )
    md = generate_markdown(roles, playbooks, reusable)
    with open(config["output_file"], "w") as f:
        f.write(md)
    print(f"📘 Generated {config['output_file']}")


if __name__ == "__main__":
    try:
        main()
    except (DocumentationError, OSError) as error:
        print(f"Error: {error}\nDocumentation generation failed.", file=sys.stderr)
        sys.exit(1)

# scenario-members.tf
locals {
  # Keep multi-scenario tag values stable and predictable.
  scenario_order = [
    "d1", "d2", "d1pf", "d2pf",
    "ppf", "p1", "p2", "p3", "p4", "p5",
    "d1pn", "d2pn", "none",
  ]

  # Maintain Scenario membership here. Terraform derives each VM's slash-
  # delimited Scenario tag value from this inverse mapping.
  scenario_members = {
    d1 = [
      "detections-dmz-exchange-srv1",
      "detections-addc-srv1",
      "detections-file-srv1",
      "detections-win11-desk1",
      "detections-win11-desk2",
      "detections-win11-desk3",
      "detections-win11-desk4",
    ]
    d2 = [
      "detections-dmz-sso-srv1",
      "detections-dmz-guac-srv1",
      "detections-vcenter-srv1",
      "detections-ubuntu-desk1",
    ]
    d1pf = [
      "detections-dmz-exchange-srv1",
      "detections-addc-srv1",
      "detections-file-srv1",
      "detections-win11-desk1",
      "detections-win11-desk2",
      "detections-win11-desk3",
      "detections-win11-desk4",
    ]
    d2pf = [
      "detections-vcenter-srv1",
      "detections-ubuntu-desk1",
    ]
    ppf = [
      "protections-dmz-exchange-srv1",
      "protections-addc-srv1",
      "protections-file-srv1",
      "protections-vcenter-srv1",
      "protections-win11-desk1",
      "protections-win11-desk2",
      "protections-win11-desk3",
      "protections-ubuntu-desk1",
    ]
    p1 = ["protections-win11-desk1"]
    p2 = ["protections-win11-desk2"]
    p3 = ["protections-win11-desk3"]
    p4 = [
      "protections-dmz-guac-srv1",
      "protections-vcenter-srv1",
      "protections-ubuntu-desk1",
    ]
    p5 = ["protections-dmz-sso-srv1"]
    d1pn = [
      "protections-win11-desk1",
      "protections-win11-desk3",
    ]
    d2pn = [
      "protections-win11-desk2",
      "protections-ubuntu-desk1",
    ]
    none = [
      "red-kali1",
      "red-win-jumpbox1",
      "red-win-jumpbox2",
      "dns-srv1",
      "choco-srv1",
      "web-srv1",
      "web-srv2",
      "postfix-srv1",
      "preflights-box1",
    ]
  }

  scenario_instances = toset(flatten(values(local.scenario_members)))

  scenario_value_by_instance = {
    for instance_name in local.scenario_instances :
    instance_name => join("/", [
      for scenario in local.scenario_order : scenario
      if contains(lookup(local.scenario_members, scenario, []), instance_name)
    ])
  }
}

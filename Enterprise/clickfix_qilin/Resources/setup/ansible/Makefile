#
# See `make help` for a list of all available commands.
#


# [Vendor] run `make <target> V=vendor` to pass the vendor (range name)
V ?= "enterpriseround8"

TARGET ?= ""
TERRAFORM_PATH = ../terraform/$(V)
SSH_PRIV_KEY := ../terraform/$(V)/aws1
ANSIBLE_ROLES_DIR := $(HOME)/.ansible/roles/
ANSIBLE_VAULT := $(HOME)/.ansible/vault/.totp_vault_pass.txt
INVENTORY_FILE := inventory/$(V).yml

.DEFAULT_GOAL := help

.PHONY: help
help:
	@grep -E '^[a-zA-Z_-]+:.*?## .*$$' $(MAKEFILE_LIST) | sort | awk 'BEGIN {FS = ":.*?## "}; {printf "\033[36m%-30s\033[0m %s\n", $$1, $$2}'

check-path: # checks whether V is set
	@if [ -z "$(V)" ]; then \
		echo "Error: V is not set. Use 'make deploy V=<value>'."; \
		exit 1; \
	fi
	@if [ ! -d "$(TERRAFORM_PATH)" ]; then \
		echo "Error: Directory $(TERRAFORM_PATH) does not exist."; \
		exit 1; \
	fi

check-vpn: check-path # checks whether dns is reachable
	@ansible -m ping dns-srv1 -i $(INVENTORY_FILE) -e "ansible_ssh_private_key_file=../terraform/$(V)/aws1" || (echo "Error: Connection test failed. Check VPN"; exit 1)

check-domain-health: check-vpn ## check domain join health for all range hosts
	$(info checking domain join health for all hosts in range $(V)...)
	ansible-playbook -v -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/tasks/check-domain-health.yml

show: ## usage: make show TARGET=create-domain
	@if [ -z "$(TARGET)" ]; then \
		echo "Error: TARGET is not set. Use 'make show TARGET=<target>'."; \
		exit 1; \
	fi
	@awk "/^$(TARGET)[: ]/{found=1; next} found && /^[^\t]/{exit} found && /ansible-playbook/{print}" $(MAKEFILE_LIST) | \
		grep -o "playbooks/[^ ]*"

# --------------------------------------------------------------------
corebaseline: check-path check-vpn install-ansible-modules ## deploy core baseline victim configs
	ansible-playbook -vvv -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/core/_baseline.yml

deploy: check-path check-vpn install-ansible-modules ## deploy scenario configs
	ansible-playbook -vvv -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/scenario/_deploy.yml
	ansible-playbook -v -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/scenario/update-authentik-postdeploy.yml
	ansible-playbook -v -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/scenario/stage_s3_detections_files.yml
	ansible-playbook -v -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/scenario/stage_s3_protections_files.yml

# --------------------------------------------------------------------
get-list-of-hosts-with-ip: ## print out list of hosts and their ip addresses
	@ansible-inventory --list --yaml -i $(INVENTORY_FILE) | grep -E '^\s+ansible_host:\s' -B1 | grep -E '^\s+[^[:space:]]|ansible_host' | sed 'N;s/\n[[:space:]]*ansible_host: /: /' | sed 's/^[[:space:]]*//'

fix-key-perms: check-path ## fix aws ssh key permissions
	@echo Running with vendor terraform: $(TERRAFORM_PATH)
	$(info Change key permissions... $(SSH_PRIV_KEY))
	chmod 600 $(SSH_PRIV_KEY)

generate-keys: check-path ## create and push aws keys for s3 users
	@echo "Generating keys for vendor: $(V)"
	ansible-playbook -v -i inventory/$(V).yml -e "range_name=$(V)" playbooks/scenario/s3-keys.yml

install-ansible-modules: fix-key-perms ## install custom ansible roles locally
	$(info installing custom ansible roles locally)
	ansible-galaxy install -r requirements.yml
	mkdir -p $(ANSIBLE_ROLES_DIR)
	cp -a roles/* $(ANSIBLE_ROLES_DIR)

configure-rds: install-ansible-modules check-vpn ## configure remote desktop services servers
	$(info configuring rds servers...)
	ansible-playbook -vvv -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/tasks/configure-rds.yml

create-domain: install-ansible-modules check-vpn ## create ad domains
	ansible-playbook -vv -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/core/configure-addc-detections.yml
	ansible-playbook -vv -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/core/configure-addc-detections-gpo.yml
	ansible-playbook -vv -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/core/configure-addc-protections.yml
	ansible-playbook -vv -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/core/configure-addc-protections-gpo.yml

create-domain-users: install-ansible-modules check-vpn ## ensure all users and groups exist
	ansible-playbook -vv -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/core/configure-addc-detections.yml --tags "users"
	ansible-playbook -vv -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/core/configure-addc-protections.yml --tags "users"

setup-local-admin: check-vpn ## ensure windows boxes have local admin groups configured
	ansible-playbook -vv -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/core/add-system-local-admin.yml

setup-local-mount: check-vpn ## ensure windows boxes have shared drives mounted
	ansible-playbook -vv -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/scenario/single-host-share-mount.yml

cloudwatch-monitoring: check-vpn ## deploy monitoring config
	ansible-playbook -vv -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/scenario/cloudwatch-monitoring.yml

configure-dns: check-path ## configure support unbound dns
	$(info configure DNS only)
	ansible-playbook -v -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/core/configure-dns.yml

configure-file-servers: install-ansible-modules ## configure file servers
	$(info configure file servers)
	ansible-playbook -v -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/core/configure-file-servers.yml

configure-linux-docker: install-ansible-modules ## configure docker endpoints
	$(info configure docker endpoints)
	ansible-playbook -v -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/core/configure-linux-docker.yml

configure-vcenter: install-ansible-modules ## configure vcenter
	$(info configure vcenter servers)
	ansible-playbook -vvv -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/scenario/vcenter.yml
	ansible-playbook -vvv -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/scenario/vcenter-port-forwarding.yml
	ansible-playbook -vvv -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/scenario/vcenter-dns.yml
	ansible-playbook -vvv -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/scenario/vcenter-sso.yml
	ansible-playbook -vvv -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/scenario/vcenter-ssh.yml
	ansible-playbook -vvv -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/scenario/vcenter-staging.yml

vcenter-on: install-ansible-modules ## turn on vcenter vm
	ansible-playbook -vvv -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/scenario/vcenter-on.yml

vcenter-off: install-ansible-modules ## turn on vcenter vm
	ansible-playbook -vvv -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/scenario/vcenter-off.yml

configure-vuln-edge-web-servers: install-ansible-modules ## configure vuln edge web servers - react2shell
	$(info configure web servers)
	ansible-playbook -vvv -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/scenario/vuln-edge-servers.yml

enable-ping: install-ansible-modules check-vpn ## enable ping on windows hosts
	ansible-playbook -vvv -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/core/allow-ping.yml

join-domain: install-ansible-modules check-vpn ## join all hosts to domain
	$(info joining hosts to domain...)
	ansible-playbook -v -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/core/join-win-victim-detections.yml
	ansible-playbook -v -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/core/join-win-victim-protections.yml
	ansible-playbook -v -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/core/join-linux-victim-detections.yml
	ansible-playbook -v -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/core/join-linux-victim-protections.yml

generate-certificates: install-ansible-modules check-vpn ## generate pki certs
	ansible-playbook -v -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/core/generate-certs.yml

distribute-certificates: install-ansible-modules check-vpn ## deploy pki certs to endpoints
	ansible-playbook -v -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/core/distribute-certs.yml

preflights: install-ansible-modules ## configure preflights box (vendor validation)
	ansible-playbook -v -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/core/configure-preflights.yml

fix-expired-logins: install-ansible-modules ## fix expired devadmin accounts
	$(info fixing expired logins...)
	ansible-playbook -v -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/core/util-fix-expired-login-windows.yml

fix-expired-rds: install-ansible-modules ## fix expired devadmin accounts
	$(info fixing expired rds on windows servers...)
	ansible-playbook -v -i $(INVENTORY_FILE) -e "ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/tasks/util-reset-rds-windows-servers.yml

enroll-ssm-systems: install-ansible-modules check-vpn ## enroll range systems into aws ssm mdm
	ansible-playbook -v -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/tasks/enroll-ssm-systems.yml

stage-s3-files: check-vpn ## stage s3 files for detections and protections s3
	ansible-playbook -v -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/scenario/stage_s3_detections_files.yml
	ansible-playbook -v -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/scenario/stage_s3_protections_files.yml

decoy-files: check-vpn ## decoy files on file servers
	ansible-playbook -v -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/scenario/decoy-files.yml

prepop-user-dirs: check-vpn ## prepopulate user directories on windows hosts
	ansible-playbook -v -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/scenario/victim-populate.yml

fix-winrar: check-vpn ## deploy winrar configuration so it works in explorer
	ansible-playbook -v -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/scenario/winrar-config.yml

ping-win-hosts: check-vpn ## check that win hosts are responding to ansible
	$(info checking ansible connectivity to win hosts...)
	ansible windows -i $(INVENTORY_FILE) -m win_ping

fix-exchange-timezone: install-ansible-modules ## deploy exchange servers a
	$(info fix exchange timezone setting...)
	ansible-playbook -v -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/core/exchange2019.yml --tags "exchange_mailbox_enable_users"

fix-etckeeper-linux-victims: check-vpn ## fix etckeeper install on linux endpoints
	$(info fixing etckeeper...)
	ansible-playbook -v -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/scenario/fix-etckeeper.yml

fix-vcenter-postgres-replslot: check-vpn ## fix corrupted vcenter postgres replication slot (No healthy upstream)
	$(info fixing corrupted vpostgres replication slot on vcenter...)
	ansible-playbook -v -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/scenario/fix-vcenter-postgres-replslot.yml

check-vcenter-postgres-replslot: check-vpn ## dry-run: detect vcenter postgres replication-slot corruption without changing anything
	$(info checking for corrupted vpostgres replication slot on vcenter (dry run)...)
	ansible-playbook -v -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1 dry_run=true" playbooks/scenario/fix-vcenter-postgres-replslot.yml

fix-rdp: check-vpn ## fix domain join state
	$(info fix domain join state...)
	ansible-playbook -v -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/core/repair-rdp-domain-trust.yml

gpo: ## gpo deploy
	$(info deploying gpo...)
	ansible-playbook -v -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/core/configure-addc-detections-gpo.yml
	ansible-playbook -v -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/core/configure-addc-protections-gpo.yml
	ansible-playbook -v -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/tasks/force-gp-update.yml

gpupdate: check-vpn ## update gpo only, no new gpo deployed
	$(info forcing gp update on windows victim hosts...)
	ansible-playbook -v -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/tasks/force-gp-update.yml

gather-host-info: ## gather windows host info
	$(info gather windows host info)
	ansible-playbook -v -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/tasks/gather-info.yml

cleanup: install-ansible-modules ## cleanupe hosts after provision
	ansible-playbook -v -i $(INVENTORY_FILE) -e "ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/scenario/cleanup-win.yml
	ansible-playbook -v -i $(INVENTORY_FILE) -e "ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/scenario/cleanup-linux.yml

fix-display-name-addc: install-ansible-modules ## update display name
	ansible-playbook -v -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/scenario/fix-update-display-name-addc.yml

fix-exchange-admin-groups: check-vpn ## make sure domain admins are exchange admins
	ansible-playbook -v -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/core/fix-exchange-admin-perms.yml

send-staged-emails: check-vpn ## send staged emails
	ansible-playbook -v -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/scenario/send-staged-emails.yml

add-det-ubuntu: check-vpn ## detections ubuntu desktop1
	ansible-playbook -v -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/core/join-linux-victim-detections.yml
	ansible-playbook -v -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/scenario/ubuntu-desktop.yml
	ansible-playbook -v -i $(INVENTORY_FILE) -e "range_name=$(V) ansible_ssh_private_key_file=../terraform/$(V)/aws1" playbooks/scenario/guacamole-populate-a.yml

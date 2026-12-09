locals {
  ansible_groups = {
    domain-detections  = "domain_detections"
    domain-protections = "domain_protections"
    dns                = "dns"
    preflights         = "preflights"
    redirectors        = "redirectors"
    opnsense           = "opnsense"

    linux-kali      = "linux_kali"
    linux-docker    = "linux_docker"
    linux-ubuntu    = "linux_ubuntu"
    linux-cloud     = "linux_cloud"
    linux-choco     = "linux_choco"
    linux-sso       = "linux_sso"
    linux-postfix   = "linux_postfix"
    linux-rmm       = "linux_rmm"
    linux-guacamole = "linux_guacamole"
    linux-airbyte   = "linux_airbyte"
    linux-wekan     = "linux_wekan"
    linux-gitlab    = "linux_gitlab"
    linux-rustdesk  = "linux_rustdesk"
    linux-wstunnel  = "linux_wstunnel"
    linux-mdm       = "linux_mdm"
    linux-apache    = "linux_apache"
    linux-vcenter   = "linux_vcenter"
    vcenter-vms     = "vcenter_vms"

    win-addc       = "windows_domain_controllers"
    win-server     = "windows_servers"
    win-client     = "windows_desktops"
    win-mail       = "windows_mail_servers"
    win-file       = "windows_file_servers"
    win-file-multi = "windows_file_servers_multi"
    red-jumpbox    = "red_jumpbox"
  }
}

# ansible groups organized as so:
#
# linux -|
#        |- linux_ubuntu
#        |- linux_kali
#        |- linux_cloud

# windows -|
#          |- windows_servers
#          |- windows_desktop

# concept is parent group (linux/windows) holds the general info, and any specific configuration,
# and then the child group holds the specific configuration for that subgroup (e.g. username).

## domain groups
# detections
resource "ansible_group" "domain_detections" {
  name = local.ansible_groups.domain-detections
  variables = {
    domain_tld             = var.domain_tld_detections
    domain_dns_domain_name = "${var.domain_name_detections}.${var.domain_tld_detections}"
    domain_short_name      = var.domain_name_detections
    evals_cycle            = var.category
  }
}

# protections
resource "ansible_group" "domain_protections" {
  name = local.ansible_groups.domain-protections
  variables = {
    domain_tld             = var.domain_tld_protections
    domain_dns_domain_name = "${var.domain_name_protections}.${var.domain_tld_protections}"
    domain_short_name      = var.domain_name_protections
    evals_cycle            = var.category
  }
}

## linux groups
resource "ansible_group" "linux" {
  name = "linux"

  children = [
    local.ansible_groups.linux-ubuntu,
    local.ansible_groups.linux-kali,
    local.ansible_groups.linux-cloud,
    local.ansible_groups.linux-docker
  ]

  variables = {
    ansible_ssh_private_key_file = abspath(var.ssh_private_key_path)
  }
}

resource "ansible_group" "linux_ubuntu" {
  name = local.ansible_groups.linux-ubuntu
  variables = {
    ansible_user = "ubuntu"
  }
}

resource "ansible_group" "linux_kali" {
  name = local.ansible_groups.linux-kali
  variables = {
    ansible_user = "kali"
  }
}

resource "ansible_group" "linux_cloud" {
  name = local.ansible_groups.linux-cloud
  variables = {
    ansible_user         = "ubuntu"
    cloud_management_arn = "arn:aws:iam::${var.cloud-account-management-id}:role/CrossAccountAccess"
    detections_acct_arn  = "arn:aws:iam::${local.detections-cloud-account-id}:role/CrossAccountAccess"
    protections_acct_arn = "arn:aws:iam::${local.protections-cloud-account-id}:role/CrossAccountAccess"
  }
}

resource "ansible_group" "linux_preflights" {
  name = local.ansible_groups.preflights
}


## windows groups
resource "ansible_group" "windows" {
  name = "windows"
  children = [
    local.ansible_groups.win-client,
    local.ansible_groups.win-server,
    local.ansible_groups.win-addc,
    local.ansible_groups.win-file,
    local.ansible_groups.win-mail,
    local.ansible_groups.red-jumpbox,
  ]
  variables = {
    ansible_ssh_private_key_file         = abspath(var.ssh_private_key_path)
    ansible_user                         = var.admin_username
    ansible_password                     = var.admin_password
    ansible_port                         = 5986
    ansible_connection                   = "winrm"
    ansible_winrm_server_cert_validation = "ignore"
    ansible_winrm_operation_timeout_sec  = 120
    ansible_winrm_read_timeout_sec       = 240
  }
}

resource "ansible_group" "windows_desktops" {
  name = local.ansible_groups.win-client
  variables = {
    ansible_user          = var.admin_username
    ansible_password      = var.admin_password
    ansible_become_method = "runas"
    ansible_become_user   = var.admin_username
    ansible_become_pass   = var.admin_password
  }
}

resource "ansible_group" "windows_servers" {
  name = local.ansible_groups.win-server
  variables = {
    ansible_user          = var.admin_username
    ansible_password      = var.admin_password
    ansible_become_method = "runas"
    ansible_become_user   = var.admin_username
    ansible_become_pass   = var.admin_password
  }
}

resource "ansible_group" "windows_domain_controllers" {
  name = local.ansible_groups.win-addc
}

resource "ansible_group" "windows_file_servers" {
  name = local.ansible_groups.win-file
}

resource "ansible_group" "red_jumpbox_servers" {
  name = local.ansible_groups.red-jumpbox
}

## needed for ansible inv.
output "vendor_uuid" {
  value = md5(local.name-prefix)
}

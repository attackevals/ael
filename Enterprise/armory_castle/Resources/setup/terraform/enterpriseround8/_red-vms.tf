# _____________________________________________________________________________________
#
# INTERNAL VMS
#   * (1) Kali C2 Server
#   * (1) Attacker IDP server
#
# _____________________________________________________________________________________

locals {
  # metadata
  attacker_scope          = "red"
  attacker_tags           = merge(module.defaults.tags, { Scope : local.attacker_scope }, { Context : local.attacker_scope })
  attacker_purple_s3_role = "Ec2AllowPurpleMountS3"

  # networking
  attacker-redirect-cidr = "8.13.0.0/16"

  # IP addresses
  attacker-ip = {
    kali1 = cidrhost(local.neutral-vpc-cidr, 70)
    kali1-list = [
      cidrhost(local.neutral-vpc-cidr, 71),
      cidrhost(local.neutral-vpc-cidr, 72)
    ]
    # 12.78.110.37
    win-jumpbox1 = cidrhost(local.neutral-support-cidr, 256 * 110 + 37)
    win-jumpbox1-list = [
      cidrhost(local.neutral-support-cidr, 256 * 110 + 38),
      cidrhost(local.neutral-support-cidr, 256 * 110 + 39)
    ]
    # sso-srv1 = cidrhost(local.neutral-vpc-cidr, 100)

    # 12.78.110.38
    win-jumpbox2 = cidrhost(local.neutral-redirect4-cidr, 38)
    win-jumpbox2-list = [
      cidrhost(local.neutral-redirect4-cidr, 40),
      cidrhost(local.neutral-redirect4-cidr, 41)
    ]
  }

  # AWS Names and Hostnames
  attacker-vms = {
    kali1 = {
      vm-name  = "${local.name-prefix}-red-${local.machine-names.kali1}"
      hostname = "trex"
    }
    win-jumpbox1 = {
      vm-name  = "${local.name-prefix}-red-${local.machine-names.win-jumpbox1}"
      hostname = "jumpbox"
    }
    win-jumpbox2 = {
      vm-name  = "${local.name-prefix}-red-${local.machine-names.win-jumpbox2}"
      hostname = "jumpbox2"
    }
  }
}

######################################################################################
## [INTERNAL] Kali
######################################################################################
module "red-kali1" {
  scope             = local.scope.attacker
  source            = "../modules/aws/base-vm"
  description       = "[RED] Kali Attack Platform VM"
  platform          = local.platform.kali
  snapshot_required = false

  # ami_id            = module.amis.linux-kali
  ami_id            = local.amis["trex"]
  iam_role          = local.attacker_purple_s3_role
  instance_type     = local.instance-type-large
  availability_zone = var.aws-region-az

  name               = local.attacker-vms.kali1.vm-name
  hostname           = local.attacker-vms.kali1.hostname
  subnet_id          = aws_subnet.neutral.id
  private_ip         = local.attacker-ip.kali1
  private_ips        = local.attacker-ip.kali1-list
  security_group_ids = tolist(local.neutral-security-groups-to-apply)
  key_name           = aws_key_pair.ssh-key-pair.key_name
  disk_size          = local.disk-size.kali
  disk_type          = local.standard-disk
  admin_username     = var.admin_username
  admin_password     = var.admin_password
  tags               = merge(local.attacker_tags, { Scenario = local.scenario_value_by_instance["red-kali1"] })
}

resource "ansible_host" "red-kali1" {
  name   = "red-kali1"
  groups = toset([local.scope.attacker, local.context.attacker, local.ansible_groups.linux-kali])

  variables = {
    ansible_host = module.red-kali1.ip
    hostname     = module.red-kali1.hostname
    fqdn         = module.red-kali1.hostname
    # gitlab_pat_secret_name = "${local.name-prefix}-gitlab-pat-atargaryen"
  }
}

######################################################################################
## [INTERNAL] Windows Server 2022 Jumpbox - (1)
######################################################################################
module "red-win-jumpbox1" {
  scope             = local.scope.attacker
  source            = "../modules/aws/base-vm"
  description       = "[RED] Windows Attack Platform VM"
  platform          = local.platform.win-srv
  snapshot_required = true
  get_password_data = false

  #   ami_id            = module.amis.windows-server-2025
  ami_id            = local.amis["jumpbox"]
  iam_role          = local.roles.cwagent-policy
  instance_type     = local.instance-type-large
  availability_zone = var.aws-region-az

  name               = local.attacker-vms.win-jumpbox1.vm-name
  hostname           = local.attacker-vms.win-jumpbox1.hostname
  subnet_id          = aws_subnet.neutral-support.id
  private_ip         = local.attacker-ip.win-jumpbox1
  private_ips        = local.attacker-ip.win-jumpbox1-list
  security_group_ids = tolist(local.neutral-security-groups-to-apply)
  disk_size          = local.disk-size.win11-desk
  disk_type          = local.standard-disk
  key_name           = aws_key_pair.ssh-key-pair.key_name

  admin_username       = var.admin_username
  admin_password       = var.admin_password
  ssh_private_key_path = var.ssh_private_key_path
  tags                 = merge(local.attacker_tags, { Scenario = local.scenario_value_by_instance["red-win-jumpbox1"] })
}

resource "ansible_host" "red-win-jumpbox1" {
  name   = "red-win-jumpbox1"
  groups = toset([local.scope.attacker, local.context.attacker, local.ansible_groups.win-server, local.ansible_groups.red-jumpbox])

  variables = {
    ansible_host = module.red-win-jumpbox1.ip
    hostname     = module.red-win-jumpbox1.hostname
    fqdn         = module.red-win-jumpbox1.hostname
  }
}

module "red-win-jumpbox2" {
  scope             = local.scope.attacker
  source            = "../modules/aws/base-vm"
  description       = "[RED] Windows Attack Platform VM"
  platform          = local.platform.win-srv
  snapshot_required = true
  get_password_data = false

  #   ami_id            = module.amis.windows-server-2025
  ami_id            = local.amis["jumpbox2"]
  iam_role          = local.roles.cwagent-policy
  instance_type     = local.instance-type-large
  availability_zone = var.aws-region-az

  name               = local.attacker-vms.win-jumpbox2.vm-name
  hostname           = local.attacker-vms.win-jumpbox2.hostname
  subnet_id          = aws_subnet.neutral-redirect4.id
  private_ip         = local.attacker-ip.win-jumpbox2
  private_ips        = local.attacker-ip.win-jumpbox2-list
  security_group_ids = tolist(local.neutral-security-groups-to-apply)
  disk_size          = local.disk-size.win11-desk
  disk_type          = local.standard-disk
  key_name           = aws_key_pair.ssh-key-pair.key_name

  admin_username       = var.admin_username
  admin_password       = var.admin_password
  ssh_private_key_path = var.ssh_private_key_path
  tags                 = merge(local.attacker_tags, { Scenario = local.scenario_value_by_instance["red-win-jumpbox2"] })
}

resource "ansible_host" "red-win-jumpbox2" {
  name   = "red-win-jumpbox2"
  groups = toset([local.scope.attacker, local.context.attacker, local.ansible_groups.win-server, local.ansible_groups.red-jumpbox])

  variables = {
    ansible_host = module.red-win-jumpbox2.ip
    hostname     = module.red-win-jumpbox2.hostname
    fqdn         = module.red-win-jumpbox2.hostname
  }
}

# _____________________________________________________________________________________
#
# External Benevolent VMS
#   * (1) External DNS Server
#   * (1) Ubuntu Server - Choco Mirror
#   * (1) Ubuntu Server - Postfix
#   * (2) Ubuntu Server - Web Servers
#
# _____________________________________________________________________________________

locals {

  neutral-ips = {
    dns-srv1        = cidrhost(local.neutral-support-cidr, 60)
    choco-srv1      = cidrhost(local.neutral-support-cidr, 92)
    postfix-srv1    = cidrhost(local.neutral-support-cidr, 95)
    web-srv1        = cidrhost(local.neutral-support-cidr, 97)
    web-srv2        = cidrhost(local.neutral-support-cidr, 98)
    preflights-box1 = cidrhost(local.neutral-support-cidr, 120) # (Internal)
  }

  neutral-vms = {
    dns-srv1 = {
      vm-name  = "${local.name-prefix}-${local.context.neutral}-${local.machine-names.dns-srv1}"
      hostname = "trilobyte"
    }
    choco-srv1 = {
      vm-name  = "${local.name-prefix}-${local.context.neutral}-${local.machine-names.choco-srv1}"
      hostname = "dunkle"
    }
    web-srv1 = {
      vm-name  = "${local.name-prefix}-${local.context.neutral}-${local.machine-names.web-srv1}"
      hostname = "opabinia"
    }
    web-srv2 = {
      vm-name  = "${local.name-prefix}-${local.context.neutral}-${local.machine-names.web-srv2}"
      hostname = "utahraptor"
    }
    postfix-srv1 = {
      vm-name  = "${local.name-prefix}-${local.context.neutral}-${local.machine-names.postfix-srv1}"
      hostname = "ammonite"
    }
    # (Internal vendor validation)
    preflights-box1 = {
      vm-name  = "${local.name-prefix}-${local.context.neutral}-${local.machine-names.preflights-box1}"
      hostname = "preflights"
    }
  }
}

######################################################################################
## [EXTERNAL] DNS Server - (1)
######################################################################################
module "dns-srv1" {
  scope             = local.scope.internal
  source            = "../modules/aws/base-vm"
  description       = local.description.dns
  platform          = local.platform.linux-ubuntu
  snapshot_required = true

  # ami_id            = module.amis.linux-ubuntu-noble
  ami_id            = local.amis["trilobyte"]
  iam_role          = local.roles.cwagent-policy
  instance_type     = local.instance-type-medium
  availability_zone = var.aws-region-az

  name               = local.neutral-vms.dns-srv1.vm-name
  hostname           = local.neutral-vms.dns-srv1.hostname
  subnet_id          = aws_subnet.neutral-support.id
  private_ip         = local.neutral-ips.dns-srv1
  security_group_ids = tolist(local.neutral-security-groups-to-apply)
  key_name           = aws_key_pair.ssh-key-pair.key_name
  disk_size          = local.disk-size.mail-srv
  disk_type          = local.standard-disk

  admin_username       = var.admin_username
  admin_password       = var.admin_password
  ssh_private_key_path = var.ssh_private_key_path
  tags                 = merge(local.support-tags, { Scenario = local.scenario_value_by_instance["dns-srv1"] })
}

resource "ansible_host" "dns-srv1" {
  name   = "dns-srv1"
  groups = toset([local.scope.internal, local.context.support, local.ansible_groups.linux-ubuntu, local.ansible_groups.dns])

  variables = {
    ansible_host = module.dns-srv1.ip
    hostname     = module.dns-srv1.hostname
    fqdn         = module.dns-srv1.hostname
  }
}


######################################################################################
## [NEUTRAL] Ubuntu Choco Mirror (1)
######################################################################################
module "choco-srv1" {
  scope             = local.scope.internal
  source            = "../modules/aws/base-vm"
  description       = local.description.choco
  platform          = local.platform.linux-ubuntu
  snapshot_required = true

  #   ami_id            = module.amis.linux-ubuntu-noble
  ami_id            = local.amis["dunkle"]
  iam_role          = local.roles.cwagent-policy
  instance_type     = local.instance-type-medium
  availability_zone = var.aws-region-az

  name               = local.neutral-vms.choco-srv1.vm-name
  hostname           = local.neutral-vms.choco-srv1.hostname
  subnet_id          = aws_subnet.neutral-support.id
  private_ip         = local.neutral-ips.choco-srv1
  security_group_ids = tolist(local.neutral-security-groups-to-apply)
  key_name           = aws_key_pair.ssh-key-pair.key_name
  disk_size          = local.disk-size.mail-srv
  disk_type          = local.standard-disk

  admin_username       = var.admin_username
  admin_password       = var.admin_password
  ssh_private_key_path = var.ssh_private_key_path
  tags                 = merge(local.support-tags, { Scenario = local.scenario_value_by_instance["choco-srv1"] })
}

resource "ansible_host" "choco-srv1" {
  name   = "choco-srv1"
  groups = toset([local.scope.internal, local.context.support, local.ansible_groups.linux-ubuntu, local.ansible_groups.linux-choco, local.ansible_groups.linux-docker])

  variables = {
    ansible_host = module.choco-srv1.ip
    hostname     = module.choco-srv1.hostname
    fqdn         = module.choco-srv1.hostname
  }
}


######################################################################################
## [NEUTRAL] Ubuntu Web Server (2)
######################################################################################
module "web-srv1" {
  scope             = local.scope.internal
  source            = "../modules/aws/base-vm"
  description       = local.description.web-ext
  platform          = local.platform.linux-ubuntu
  snapshot_required = true

  #   ami_id            = module.amis.linux-ubuntu-noble
  ami_id            = local.amis["opabinia"]
  iam_role          = local.roles.cwagent-policy
  instance_type     = local.instance-type-medium
  availability_zone = var.aws-region-az

  name               = local.neutral-vms.web-srv1.vm-name
  hostname           = local.neutral-vms.web-srv1.hostname
  subnet_id          = aws_subnet.neutral-support.id
  private_ip         = local.neutral-ips.web-srv1
  security_group_ids = tolist(local.neutral-security-groups-to-apply)
  key_name           = aws_key_pair.ssh-key-pair.key_name
  disk_size          = local.disk-size.mail-srv
  disk_type          = local.standard-disk

  admin_username       = var.admin_username
  admin_password       = var.admin_password
  ssh_private_key_path = var.ssh_private_key_path
  tags                 = merge(local.support-tags, { Scenario = local.scenario_value_by_instance["web-srv1"] })
}

resource "ansible_host" "web-srv1" {
  name   = "web-srv1"
  groups = toset([local.scope.internal, local.context.neutral, local.ansible_groups.linux-ubuntu, local.ansible_groups.linux-apache, local.ansible_groups.linux-docker])

  variables = {
    ansible_host = module.web-srv1.ip
    hostname     = module.web-srv1.hostname
    fqdn         = module.web-srv1.hostname
  }
}


module "web-srv2" {
  scope             = local.scope.internal
  source            = "../modules/aws/base-vm"
  description       = local.description.web-ext
  platform          = local.platform.linux-ubuntu
  snapshot_required = true

  #   ami_id            = module.amis.linux-ubuntu-noble
  ami_id            = local.amis["utahraptor"]
  iam_role          = local.roles.cwagent-policy
  instance_type     = local.instance-type-medium
  availability_zone = var.aws-region-az

  name               = local.neutral-vms.web-srv2.vm-name
  hostname           = local.neutral-vms.web-srv2.hostname
  subnet_id          = aws_subnet.neutral-support.id
  private_ip         = local.neutral-ips.web-srv2
  security_group_ids = tolist(local.neutral-security-groups-to-apply)
  key_name           = aws_key_pair.ssh-key-pair.key_name
  disk_size          = local.disk-size.mail-srv
  disk_type          = local.standard-disk

  admin_username       = var.admin_username
  admin_password       = var.admin_password
  ssh_private_key_path = var.ssh_private_key_path
  tags                 = merge(local.support-tags, { Scenario = local.scenario_value_by_instance["web-srv2"] })
}

resource "ansible_host" "web-srv2" {
  name   = "web-srv2"
  groups = toset([local.scope.internal, local.context.neutral, local.ansible_groups.linux-ubuntu, local.ansible_groups.linux-apache, local.ansible_groups.linux-docker])

  variables = {
    ansible_host = module.web-srv2.ip
    hostname     = module.web-srv2.hostname
    fqdn         = module.web-srv2.hostname
  }
}


######################################################################################
## [EXTERNAL] Ubuntu Server - Postfix 1
######################################################################################
module "postfix-srv1" {
  scope             = local.scope.internal
  source            = "../modules/aws/base-vm"
  description       = local.description.postfix
  platform          = local.platform.postfix
  snapshot_required = true

  #   ami_id            = module.amis.linux-ubuntu-noble
  ami_id            = local.amis["ammonite"]
  iam_role          = local.roles.cwagent-policy
  instance_type     = local.instance-type-extra-small
  availability_zone = var.aws-region-az

  name               = local.neutral-vms.postfix-srv1.vm-name
  hostname           = local.neutral-vms.postfix-srv1.hostname
  subnet_id          = aws_subnet.neutral-support.id
  private_ip         = local.neutral-ips.postfix-srv1
  security_group_ids = tolist(local.neutral-security-groups-to-apply)
  key_name           = aws_key_pair.ssh-key-pair.key_name
  disk_size          = local.disk-size.postfix
  disk_type          = local.standard-disk

  admin_username       = var.admin_username
  admin_password       = var.admin_password
  ssh_private_key_path = var.ssh_private_key_path
  tags                 = merge(local.support-tags, { Scenario = local.scenario_value_by_instance["postfix-srv1"] })
}

resource "ansible_host" "postfix-srv1" {
  name   = "postfix-srv1"
  groups = toset([local.scope.internal, local.context.support, local.ansible_groups.linux-ubuntu, local.ansible_groups.linux-postfix])

  variables = {
    ansible_host = module.postfix-srv1.ip
    hostname     = module.postfix-srv1.hostname
    fqdn         = module.postfix-srv1.hostname
  }
}


######################################################################################
## [PREFLIGHTS] Ubuntu Box - (1)
######################################################################################
module "preflights-box1" {
  scope             = local.scope.internal
  source            = "../modules/aws/base-vm"
  description       = local.description.preflights-box
  platform          = local.platform.preflights
  snapshot_required = false
  get_password_data = false

  #   ami_id            = module.amis.linux-kali
  ami_id            = local.amis["preflights"]
  iam_role          = local.roles.cwagent-policy
  instance_type     = local.instance-type-small
  availability_zone = var.aws-region-az

  name               = local.neutral-vms.preflights-box1.vm-name
  hostname           = local.neutral-vms.preflights-box1.hostname
  subnet_id          = aws_subnet.neutral-support.id
  private_ip         = local.neutral-ips.preflights-box1
  security_group_ids = tolist(local.neutral-security-groups-to-apply)
  key_name           = aws_key_pair.ssh-key-pair.key_name
  disk_size          = local.disk-size.preflights-box
  disk_type          = local.standard-disk
  admin_username     = var.admin_username
  admin_password     = var.admin_password
  tags               = merge(local.neutral-tags, { Scenario = local.scenario_value_by_instance["preflights-box1"] })
}

resource "ansible_host" "preflights-box1" {
  name   = "preflights-box1"
  groups = toset([local.scope.internal, local.context.neutral, local.ansible_groups.linux-docker, local.ansible_groups.preflights])

  variables = {
    ansible_host           = module.preflights-box1.ip
    ansible_user           = "kali"
    hostname               = module.preflights-box1.hostname
    fqdn                   = module.preflights-box1.hostname
    vendor_ssh_private_key = sensitive(file(basename(var.ssh_private_key_path_vendor)))
    vendor_ssh_public_key  = file(basename(var.ssh_public_key_path_vendor))
  }
}

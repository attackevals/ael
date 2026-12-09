# _________________________ DETECTIONS VPC ON-PREM VMs _________________________________________________________________
#  Server Subnet [3]:
#    - AD/DC Server       (Windows Server 2025)
#    - File Server        (Windows Server 2025)
#    - vCenter Server     (Ubuntu Base)
#
#  Desktop Subnet [5]:
#   - Desktop1            (Windows 11)
#   - Desktop2            (Windows 11)
#   - Desktop3            (Windows 11)
#   - Desktop4            (Windows 11)
#   - Desktop5            (Linux Ubuntu Noble)
# ______________________________________________________________________________________________________________________


locals {
  detections-ips = {
    # SERVERS --------------------------------------------
    addc-srv1    = cidrhost(local.detections-cidr-srv, 100)
    file-srv1    = cidrhost(local.detections-cidr-srv, 101)
    vcenter-srv1 = cidrhost(local.detections-cidr-srv, 102)

    # DESKTOPS -------------------------------------------
    win11-desk1 = cidrhost(local.detections-cidr-desk, 101)
    win11-desk2 = cidrhost(local.detections-cidr-desk, 102)
    win11-desk3 = cidrhost(local.detections-cidr-desk, 103)
    win11-desk4 = cidrhost(local.detections-cidr-desk, 104)

    ubuntu-desk1 = cidrhost(local.detections-cidr-desk, 105)
  }

  detections-vms = {
    # SERVERS --------------------------------------------------------------------------------------
    addc-srv1 = {
      vm-name  = "${local.name-prefix}-${local.context.detections}-${local.machine-names.addc-srv1}"
      hostname = "triceratops"
    }
    file-srv1 = {
      vm-name  = "${local.name-prefix}-${local.context.detections}-${local.machine-names.file-srv1}"
      hostname = "stego"
    }
    vcenter-srv1 = {
      vm-name  = "${local.name-prefix}-${local.context.detections}-${local.machine-names.vcenter-srv1}"
      hostname = "brachio"
    }

    # DESKTOPS --------------------------------------------------------------------------------------
    win11-desk1 = {
      vm-name  = "${local.name-prefix}-${local.context.detections}-${local.machine-names.win11-desk1}"
      hostname = "dimetrodon"
    }
    win11-desk2 = {
      vm-name  = "${local.name-prefix}-${local.context.detections}-${local.machine-names.win11-desk2}"
      hostname = "pterodactyl"
    }
    win11-desk3 = {
      vm-name  = "${local.name-prefix}-${local.context.detections}-${local.machine-names.win11-desk3}"
      hostname = "megalo"
    }
    win11-desk4 = {
      vm-name  = "${local.name-prefix}-${local.context.detections}-${local.machine-names.win11-desk4}"
      hostname = "cerato"
    }

    ubuntu-desk1 = {
      vm-name  = "${local.name-prefix}-${local.context.detections}-${local.machine-names.ubuntu-desk1}"
      hostname = "hippodraco"
    }
  }
}

######################################################################################
## [VICTIM] AD/DC Server - (1)
######################################################################################
module "detections-addc-srv1" {
  scope             = local.scope.victim
  source            = "../modules/aws/base-vm-win"
  description       = local.description.addc
  platform          = local.platform.win-srv
  snapshot_required = true
  get_password_data = false

  # ami_id            = module.amis.windows-server-2025
  ami_id            = local.amis["triceratops"]
  iam_role          = local.roles.cwagent-policy-vcenter
  instance_type     = local.instance-type-large
  availability_zone = var.aws-region-az

  name               = local.detections-vms.addc-srv1.vm-name
  hostname           = local.detections-vms.addc-srv1.hostname
  subnet_id          = aws_subnet.detections-servers.id
  private_ip         = local.detections-ips.addc-srv1
  security_group_ids = tolist(local.detections-security-groups-to-apply)
  key_name           = aws_key_pair.ssh-key-pair.key_name
  disk_size          = local.disk-size.addc-srv
  disk_type          = local.standard-disk

  # Windows AD/DC only
  #  active_directory_netbios_name = var.win_netbios_name
  #  active_directory_domain_name  = var.win_domain_name
  admin_username       = var.admin_username
  admin_password       = var.admin_password
  ssh_private_key_path = var.ssh_private_key_path
  tags                 = merge(local.detections-tags, { Scenario = local.scenario_value_by_instance["detections-addc-srv1"] })
}

resource "ansible_host" "detections-addc-srv1" {
  name   = "detections-addc-srv1"
  groups = toset([local.scope.victim, local.context.detections, local.ansible_groups.win-addc, local.ansible_groups.win-server, local.ansible_groups.domain-detections, local.ansible_groups.vcenter-vms])

  variables = {
    ansible_host = module.detections-addc-srv1.ip
    hostname     = module.detections-addc-srv1.hostname
    fqdn         = module.detections-addc-srv1.hostname
  }
}

######################################################################################
## [VICTIM] File Server - (1)
######################################################################################
module "detections-file-srv1" {
  scope             = local.scope.victim
  source            = "../modules/aws/file-vm-win"
  description       = local.description.file
  platform          = local.platform.win-srv
  snapshot_required = true
  get_password_data = false

  #   ami_id            = module.amis.windows-server-2025 #
  ami_id            = local.amis["stego"]
  iam_role          = local.roles.cwagent-policy
  instance_type     = local.instance-type-medium
  availability_zone = var.aws-region-az

  disk_type         = local.standard-disk
  disk_size         = local.disk-size.file-srv-disk-1
  disk_size_volumes = local.disk-size.file-srv-disk-3
  count_volumes     = 1

  name               = local.detections-vms.file-srv1.vm-name
  hostname           = local.detections-vms.file-srv1.hostname
  subnet_id          = aws_subnet.detections-servers.id
  private_ip         = local.detections-ips.file-srv1
  security_group_ids = tolist(local.detections-security-groups-to-apply)
  key_name           = aws_key_pair.ssh-key-pair.key_name

  admin_username       = var.admin_username
  admin_password       = var.admin_password
  ssh_private_key_path = var.ssh_private_key_path
  tags                 = merge(local.detections-tags, { Scenario = local.scenario_value_by_instance["detections-file-srv1"] })
}

resource "ansible_host" "detections-file-srv1" {
  name   = "detections-file-srv1"
  groups = toset([local.scope.victim, local.context.detections, local.ansible_groups.win-server, local.ansible_groups.win-file, local.ansible_groups.domain-detections])

  variables = {
    ansible_host = module.detections-file-srv1.ip
    hostname     = module.detections-file-srv1.hostname
    fqdn         = module.detections-file-srv1.hostname
  }
}

######################################################################################
## [VICTIM] Application Server - (1)
######################################################################################
module "detections-vcenter-srv1" {
  scope             = local.scope.victim
  source            = "../modules/aws/base-vm"
  description       = local.description.vcenter
  platform          = local.platform.linux-ubuntu
  snapshot_required = true
  get_password_data = false

  #   ami_id            = module.amis.esxi-vcenter
  ami_id            = local.amis["brachio"]
  iam_role          = local.roles.cwagent-policy-vcenter
  instance_type     = local.instance-type-vcenter
  availability_zone = var.aws-region-az

  name                 = local.detections-vms.vcenter-srv1.vm-name
  hostname             = local.detections-vms.vcenter-srv1.hostname
  subnet_id            = aws_subnet.detections-servers.id
  private_ip           = local.detections-ips.vcenter-srv1
  security_group_ids   = tolist(local.detections-security-groups-to-apply)
  key_name             = aws_key_pair.ssh-key-pair.key_name
  disk_size            = local.disk-size.vcenter-srv
  disk_type            = local.standard-disk
  ssh_private_key_path = var.ssh_private_key_path
  admin_username       = var.admin_username
  admin_password       = var.admin_password
  tags = merge(
    { for k, v in local.detections-tags : k => v if k != "ShutdownOk" },
    { Scenario = local.scenario_value_by_instance["detections-vcenter-srv1"] }
  )
}

resource "ansible_host" "detections-vcenter-srv1" {
  name   = "detections-vcenter-srv1"
  groups = toset([local.scope.victim, local.context.detections, local.ansible_groups.linux-ubuntu, local.ansible_groups.linux-vcenter, local.ansible_groups.domain-detections])

  variables = {
    ansible_host = module.detections-vcenter-srv1.ip
    hostname     = module.detections-vcenter-srv1.hostname
    fqdn         = module.detections-vcenter-srv1.hostname
  }
}


######################################################################################
## [VICTIM] Windows 11 Desktops - (4)
######################################################################################
module "detections-win11-desk1" {
  scope             = local.scope.victim
  source            = "../modules/aws/base-vm"
  description       = local.description.win11-desk
  platform          = local.platform.win11-desk
  snapshot_required = true
  get_password_data = false

  #   ami_id            = module.amis.windows-desktop-11
  ami_id            = local.amis["dimetrodon"]
  iam_role          = local.roles.cwagent-policy
  instance_type     = local.instance-type-win11
  availability_zone = var.aws-region-az

  name               = local.detections-vms.win11-desk1.vm-name
  hostname           = local.detections-vms.win11-desk1.hostname
  subnet_id          = aws_subnet.detections-desktops.id
  private_ip         = local.detections-ips.win11-desk1
  security_group_ids = tolist(local.detections-security-groups-to-apply)
  disk_size          = local.disk-size.win11-desk
  disk_type          = local.standard-disk

  admin_username       = var.admin_username
  admin_password       = var.admin_password
  key_name             = aws_key_pair.ssh-key-pair.key_name
  ssh_private_key_path = var.ssh_private_key_path
  tags                 = merge(local.detections-tags, { Scenario = local.scenario_value_by_instance["detections-win11-desk1"] })
}

resource "ansible_host" "detections-win11-desk1" {
  name   = "detections-win11-desk1"
  groups = toset([local.scope.victim, local.context.detections, local.ansible_groups.win-client, local.ansible_groups.domain-detections])

  variables = {
    ansible_host = module.detections-win11-desk1.ip
    hostname     = module.detections-win11-desk1.hostname
    fqdn         = module.detections-win11-desk1.hostname
  }
}

module "detections-win11-desk2" {
  scope             = local.scope.victim
  source            = "../modules/aws/base-vm"
  description       = local.description.win11-desk
  platform          = local.platform.win11-desk
  snapshot_required = true
  get_password_data = false

  #   ami_id            = module.amis.windows-desktop-11
  ami_id            = local.amis["pterodactyl"]
  iam_role          = local.roles.cwagent-policy
  instance_type     = local.instance-type-win11
  availability_zone = var.aws-region-az

  name               = local.detections-vms.win11-desk2.vm-name
  hostname           = local.detections-vms.win11-desk2.hostname
  subnet_id          = aws_subnet.detections-desktops.id
  private_ip         = local.detections-ips.win11-desk2
  security_group_ids = tolist(local.detections-security-groups-to-apply)
  disk_size          = local.disk-size.win11-desk
  disk_type          = local.standard-disk


  admin_username       = var.admin_username
  admin_password       = var.admin_password
  key_name             = aws_key_pair.ssh-key-pair.key_name
  ssh_private_key_path = var.ssh_private_key_path
  tags                 = merge(local.detections-tags, { Scenario = local.scenario_value_by_instance["detections-win11-desk2"] })
}

resource "ansible_host" "detections-win11-desk2" {
  name   = "detections-win11-desk2"
  groups = toset([local.scope.victim, local.context.detections, local.ansible_groups.win-client, local.ansible_groups.domain-detections])

  variables = {
    ansible_host = module.detections-win11-desk2.ip
    hostname     = module.detections-win11-desk2.hostname
    fqdn         = module.detections-win11-desk2.hostname
  }
}

module "detections-win11-desk3" {
  scope             = local.scope.victim
  source            = "../modules/aws/base-vm"
  description       = local.description.win11-desk
  platform          = local.platform.win11-desk
  snapshot_required = true
  get_password_data = false

  #   ami_id            = module.amis.windows-desktop-11
  ami_id            = local.amis["megalo"]
  iam_role          = local.roles.cwagent-policy
  instance_type     = local.instance-type-win11
  availability_zone = var.aws-region-az

  name               = local.detections-vms.win11-desk3.vm-name
  hostname           = local.detections-vms.win11-desk3.hostname
  subnet_id          = aws_subnet.detections-desktops.id
  private_ip         = local.detections-ips.win11-desk3
  security_group_ids = tolist(local.detections-security-groups-to-apply)
  disk_size          = local.disk-size.win11-desk
  disk_type          = local.standard-disk


  admin_username       = var.admin_username
  admin_password       = var.admin_password
  key_name             = aws_key_pair.ssh-key-pair.key_name
  ssh_private_key_path = var.ssh_private_key_path
  tags                 = merge(local.detections-tags, { Scenario = local.scenario_value_by_instance["detections-win11-desk3"] })
}

resource "ansible_host" "detections-win11-desk3" {
  name   = "detections-win11-desk3"
  groups = toset([local.scope.victim, local.context.detections, local.ansible_groups.win-client, local.ansible_groups.domain-detections])

  variables = {
    ansible_host = module.detections-win11-desk3.ip
    hostname     = module.detections-win11-desk3.hostname
    fqdn         = module.detections-win11-desk3.hostname
  }
}

module "detections-win11-desk4" {
  scope             = local.scope.victim
  source            = "../modules/aws/base-vm"
  description       = local.description.win11-desk
  platform          = local.platform.win11-desk
  snapshot_required = true
  get_password_data = false

  #   ami_id            = module.amis.windows-desktop-11
  ami_id            = local.amis["cerato"]
  iam_role          = local.roles.cwagent-policy
  instance_type     = local.instance-type-win11
  availability_zone = var.aws-region-az

  name               = local.detections-vms.win11-desk4.vm-name
  hostname           = local.detections-vms.win11-desk4.hostname
  subnet_id          = aws_subnet.detections-desktops.id
  private_ip         = local.detections-ips.win11-desk4
  security_group_ids = tolist(local.detections-security-groups-to-apply)
  disk_size          = local.disk-size.win11-desk
  disk_type          = local.standard-disk


  admin_username       = var.admin_username
  admin_password       = var.admin_password
  key_name             = aws_key_pair.ssh-key-pair.key_name
  ssh_private_key_path = var.ssh_private_key_path
  tags                 = merge(local.detections-tags, { Scenario = local.scenario_value_by_instance["detections-win11-desk4"] })
}

resource "ansible_host" "detections-win11-desk4" {
  name   = "detections-win11-desk4"
  groups = toset([local.scope.victim, local.context.detections, local.ansible_groups.win-client, local.ansible_groups.domain-detections])

  variables = {
    ansible_host = module.detections-win11-desk4.ip
    hostname     = module.detections-win11-desk4.hostname
    fqdn         = module.detections-win11-desk4.hostname
  }
}

######################################################################################
## [VICTIM] Ubuntu Desktops - (1)
######################################################################################
module "detections-ubuntu-desk1" {
  scope             = local.scope.victim
  source            = "../modules/aws/base-vm"
  description       = local.description.linux-ubuntu
  platform          = local.platform.linux-ubuntu
  snapshot_required = true
  get_password_data = false

  # ami_id            = module.amis.linux-ubuntu-noble
  ami_id            = local.amis["hippodraco"]
  iam_role          = local.roles.cwagent-policy
  instance_type     = local.instance-type-medium
  availability_zone = var.aws-region-az

  name               = local.detections-vms.ubuntu-desk1.vm-name
  hostname           = local.detections-vms.ubuntu-desk1.hostname
  subnet_id          = aws_subnet.detections-desktops.id
  private_ip         = local.detections-ips.ubuntu-desk1
  security_group_ids = tolist(local.detections-security-groups-to-apply)
  disk_size          = local.disk-size.ubuntu-desk
  disk_type          = local.standard-disk

  admin_username       = var.admin_username
  admin_password       = var.admin_password
  key_name             = aws_key_pair.ssh-key-pair.key_name
  ssh_private_key_path = var.ssh_private_key_path
  tags                 = merge(local.detections-tags, { Scenario = local.scenario_value_by_instance["detections-ubuntu-desk1"] })
}

resource "ansible_host" "detections-ubuntu-desk1" {
  name   = "detections-ubuntu-desk1"
  groups = toset([local.scope.victim, local.context.detections, local.ansible_groups.linux-ubuntu, local.ansible_groups.domain-detections])

  variables = {
    ansible_host = module.detections-ubuntu-desk1.ip
    hostname     = module.detections-ubuntu-desk1.hostname
    fqdn         = module.detections-ubuntu-desk1.hostname
  }
}

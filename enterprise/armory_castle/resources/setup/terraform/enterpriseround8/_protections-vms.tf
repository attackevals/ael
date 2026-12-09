# _________________________ PROTECTION VPC ON-PREM VMs _________________________________________________________________
#  Server Subnet [3]:
#    - AD/DC Server       (Windows Server 2025)
#    - File Server        (Windows Server 2025)
#    - vCenter Server     (Ubuntu Base)
#
#  Desktop Subnet [4]:
#   - Desktop1            (Windows 11)
#   - Desktop2            (Windows 11)
#   - Desktop3            (Windows 11)
#   - Desktop4            (Linux Ubuntu Noble)
# ______________________________________________________________________________________________________________________


locals {

  protections-ips = {
    # SERVERS --------------------------------------------
    addc-srv1    = cidrhost(local.protections-cidr-srv, 100)
    file-srv1    = cidrhost(local.protections-cidr-srv, 101)
    vcenter-srv1 = cidrhost(local.protections-cidr-srv, 102)

    # DESKTOPS -------------------------------------------
    win11-desk1  = cidrhost(local.protections-cidr-desk, 101)
    win11-desk2  = cidrhost(local.protections-cidr-desk, 102)
    win11-desk3  = cidrhost(local.protections-cidr-desk, 103)
    ubuntu-desk1 = cidrhost(local.protections-cidr-desk, 104)
  }

  protections-vms = {
    # SERVERS --------------------------------------------------------------------------------------
    addc-srv1 = {
      vm-name  = "${local.name-prefix}-${local.context.protections}-${local.machine-names.addc-srv1}"
      hostname = "velociraptor"
    }
    file-srv1 = {
      vm-name  = "${local.name-prefix}-${local.context.protections}-${local.machine-names.file-srv1}"
      hostname = "allo"
    }
    vcenter-srv1 = {
      vm-name  = "${local.name-prefix}-${local.context.protections}-${local.machine-names.vcenter-srv1}"
      hostname = "bronto"
    }

    # DESKTOPS --------------------------------------------------------------------------------------
    win11-desk1 = {
      vm-name  = "${local.name-prefix}-${local.context.protections}-${local.machine-names.win11-desk1}"
      hostname = "ankylo"
    }
    win11-desk2 = {
      vm-name  = "${local.name-prefix}-${local.context.protections}-${local.machine-names.win11-desk2}"
      hostname = "spino"
    }
    win11-desk3 = {
      vm-name  = "${local.name-prefix}-${local.context.protections}-${local.machine-names.win11-desk3}"
      hostname = "dilopho"
    }
    ubuntu-desk1 = {
      vm-name  = "${local.name-prefix}-${local.context.protections}-${local.machine-names.ubuntu-desk1}"
      hostname = "gigano"
    }
  }
}

######################################################################################
## [VICTIM] AD/DC Server- (1)
######################################################################################
module "protections-addc-srv1" {
  scope             = local.scope.victim
  source            = "../modules/aws/base-vm-win"
  description       = local.description.addc
  platform          = local.platform.win-srv
  snapshot_required = true
  get_password_data = false

  # ami_id            = module.amis.windows-server-2025
  ami_id            = local.amis["velociraptor"]
  iam_role          = local.roles.cwagent-policy-vcenter
  instance_type     = local.instance-type-large
  availability_zone = var.aws-region-az

  name               = local.protections-vms.addc-srv1.vm-name
  hostname           = local.protections-vms.addc-srv1.hostname
  subnet_id          = aws_subnet.protections-servers.id
  private_ip         = local.protections-ips.addc-srv1
  security_group_ids = tolist(local.protections-security-groups-to-apply)
  key_name           = aws_key_pair.ssh-key-pair.key_name
  disk_size          = local.disk-size.addc-srv
  disk_type          = local.standard-disk

  # Windows AD/DC only
  #  active_directory_netbios_name = var.win_netbios_name
  #  active_directory_domain_name  = var.win_domain_name
  admin_username       = var.admin_username
  admin_password       = var.admin_password
  ssh_private_key_path = var.ssh_private_key_path
  tags                 = merge(local.protections-tags, { Scenario = local.scenario_value_by_instance["protections-addc-srv1"] })
}

resource "ansible_host" "protections-addc-srv1" {
  name   = "protections-addc-srv1"
  groups = toset([local.scope.victim, local.context.protections, local.ansible_groups.win-addc, local.ansible_groups.win-server, local.ansible_groups.domain-protections, local.ansible_groups.vcenter-vms])

  variables = {
    ansible_host = module.protections-addc-srv1.ip
    hostname     = module.protections-addc-srv1.hostname
    fqdn         = module.protections-addc-srv1.hostname
  }
}

######################################################################################
## [VICTIM] File Server - (1)
######################################################################################
module "protections-file-srv1" {
  scope             = local.scope.victim
  source            = "../modules/aws/file-vm-win"
  description       = local.description.file
  platform          = local.platform.win-srv
  snapshot_required = true
  get_password_data = false

  #   ami_id            = module.amis.windows-server-2025
  ami_id            = local.amis["allo"]
  iam_role          = local.roles.cwagent-policy
  instance_type     = local.instance-type-large
  availability_zone = var.aws-region-az

  disk_type         = local.standard-disk
  disk_size         = local.disk-size.file-srv-disk-1
  disk_size_volumes = local.disk-size.file-srv-disk-3
  count_volumes     = 4

  name               = local.protections-vms.file-srv1.vm-name
  hostname           = local.protections-vms.file-srv1.hostname
  subnet_id          = aws_subnet.protections-servers.id
  private_ip         = local.protections-ips.file-srv1
  security_group_ids = tolist(local.protections-security-groups-to-apply)
  key_name           = aws_key_pair.ssh-key-pair.key_name

  admin_username       = var.admin_username
  admin_password       = var.admin_password
  ssh_private_key_path = var.ssh_private_key_path
  tags                 = merge(local.protections-tags, { Scenario = local.scenario_value_by_instance["protections-file-srv1"] })
}

resource "ansible_host" "protections-file-srv1" {
  name   = "protections-file-srv1"
  groups = toset([local.scope.victim, local.context.protections, local.ansible_groups.win-server, local.ansible_groups.win-file, local.ansible_groups.domain-protections])

  variables = {
    ansible_host = module.protections-file-srv1.ip
    hostname     = module.protections-file-srv1.hostname
    fqdn         = module.protections-file-srv1.hostname
  }
}



######################################################################################
## [VICTIM] Application Server - (1)
######################################################################################
module "protections-vcenter-srv1" {
  scope             = local.scope.victim
  source            = "../modules/aws/base-vm"
  description       = local.description.vcenter
  platform          = local.platform.linux-ubuntu
  snapshot_required = true
  get_password_data = false

  #   ami_id            = module.amis.esxi-vcenter
  ami_id            = local.amis["bronto"]
  iam_role          = local.roles.cwagent-policy-vcenter
  instance_type     = local.instance-type-vcenter
  availability_zone = var.aws-region-az

  name                 = local.protections-vms.vcenter-srv1.vm-name
  hostname             = local.protections-vms.vcenter-srv1.hostname
  subnet_id            = aws_subnet.protections-servers.id
  private_ip           = local.protections-ips.vcenter-srv1
  security_group_ids   = tolist(local.protections-security-groups-to-apply)
  key_name             = aws_key_pair.ssh-key-pair.key_name
  disk_size            = local.disk-size.vcenter-srv
  disk_type            = local.standard-disk
  ssh_private_key_path = var.ssh_private_key_path
  admin_username       = var.admin_username
  admin_password       = var.admin_password
  tags = merge(
    { for k, v in local.protections-tags : k => v if k != "ShutdownOk" },
    { Scenario = local.scenario_value_by_instance["protections-vcenter-srv1"] }
  )
}

resource "ansible_host" "protections-vcenter-srv1" {
  name   = "protections-vcenter-srv1"
  groups = toset([local.scope.victim, local.context.protections, local.ansible_groups.linux-ubuntu, local.ansible_groups.linux-docker, local.ansible_groups.linux-vcenter, local.ansible_groups.domain-protections])

  variables = {
    ansible_host = module.protections-vcenter-srv1.ip
    hostname     = module.protections-vcenter-srv1.hostname
    fqdn         = module.protections-vcenter-srv1.hostname
  }
}

######################################################################################
## [VICTIM] Windows 11 Desktops - (3)
######################################################################################
module "protections-win11-desk1" {
  scope             = local.scope.victim
  source            = "../modules/aws/base-vm"
  description       = local.description.win11-desk
  platform          = local.platform.win11-desk
  snapshot_required = true
  get_password_data = false

  #   ami_id            = module.amis.windows-desktop-11
  ami_id            = local.amis["ankylo"]
  iam_role          = local.roles.cwagent-policy
  instance_type     = local.instance-type-win11
  availability_zone = var.aws-region-az

  name               = local.protections-vms.win11-desk1.vm-name
  hostname           = local.protections-vms.win11-desk1.hostname
  subnet_id          = aws_subnet.protections-desktops.id
  private_ip         = local.protections-ips.win11-desk1
  security_group_ids = tolist(local.protections-security-groups-to-apply)
  disk_size          = local.disk-size.win11-desk
  disk_type          = local.standard-disk

  admin_username       = var.admin_username
  admin_password       = var.admin_password
  key_name             = aws_key_pair.ssh-key-pair.key_name
  ssh_private_key_path = var.ssh_private_key_path
  tags                 = merge(local.protections-tags, { Scenario = local.scenario_value_by_instance["protections-win11-desk1"] })
}

resource "ansible_host" "protections-win11-desk1" {
  name   = "protections-win11-desk1"
  groups = toset([local.scope.victim, local.context.protections, local.ansible_groups.win-client, local.ansible_groups.domain-protections])

  variables = {
    ansible_host = module.protections-win11-desk1.ip
    hostname     = module.protections-win11-desk1.hostname
    fqdn         = module.protections-win11-desk1.hostname
  }
}

module "protections-win11-desk2" {
  scope             = local.scope.victim
  source            = "../modules/aws/base-vm"
  description       = local.description.win11-desk
  platform          = local.platform.win11-desk
  snapshot_required = true
  get_password_data = false

  #   ami_id            = module.amis.windows-desktop-11
  ami_id            = local.amis["spino"]
  iam_role          = local.roles.cwagent-policy
  instance_type     = local.instance-type-win11
  availability_zone = var.aws-region-az

  name               = local.protections-vms.win11-desk2.vm-name
  hostname           = local.protections-vms.win11-desk2.hostname
  subnet_id          = aws_subnet.protections-desktops.id
  private_ip         = local.protections-ips.win11-desk2
  security_group_ids = tolist(local.protections-security-groups-to-apply)
  disk_size          = local.disk-size.win11-desk
  disk_type          = local.standard-disk

  admin_username       = var.admin_username
  admin_password       = var.admin_password
  key_name             = aws_key_pair.ssh-key-pair.key_name
  ssh_private_key_path = var.ssh_private_key_path
  tags                 = merge(local.protections-tags, { Scenario = local.scenario_value_by_instance["protections-win11-desk2"] })
}

resource "ansible_host" "protections-win11-desk2" {
  name   = "protections-win11-desk2"
  groups = toset([local.scope.victim, local.context.protections, local.ansible_groups.win-client, local.ansible_groups.domain-protections])

  variables = {
    ansible_host = module.protections-win11-desk2.ip
    hostname     = module.protections-win11-desk2.hostname
    fqdn         = module.protections-win11-desk2.hostname
  }
}

module "protections-win11-desk3" {
  scope             = local.scope.victim
  source            = "../modules/aws/base-vm"
  description       = local.description.win11-desk
  platform          = local.platform.win11-desk
  snapshot_required = true
  get_password_data = false

  #   ami_id            = module.amis.windows-desktop-11
  ami_id            = local.amis["dilopho"]
  iam_role          = local.roles.cwagent-policy
  instance_type     = local.instance-type-win11
  availability_zone = var.aws-region-az

  name               = local.protections-vms.win11-desk3.vm-name
  hostname           = local.protections-vms.win11-desk3.hostname
  subnet_id          = aws_subnet.protections-desktops.id
  private_ip         = local.protections-ips.win11-desk3
  security_group_ids = tolist(local.protections-security-groups-to-apply)
  disk_size          = local.disk-size.win11-desk
  disk_type          = local.standard-disk

  admin_username       = var.admin_username
  admin_password       = var.admin_password
  key_name             = aws_key_pair.ssh-key-pair.key_name
  ssh_private_key_path = var.ssh_private_key_path
  tags                 = merge(local.protections-tags, { Scenario = local.scenario_value_by_instance["protections-win11-desk3"] })
}

resource "ansible_host" "protections-win11-desk3" {
  name   = "protections-win11-desk3"
  groups = toset([local.scope.victim, local.context.protections, local.ansible_groups.win-client, local.ansible_groups.domain-protections])

  variables = {
    ansible_host = module.protections-win11-desk3.ip
    hostname     = module.protections-win11-desk3.hostname
    fqdn         = module.protections-win11-desk3.hostname
  }
}

######################################################################################
## [VICTIM] Linux Ubuntu Noble Desktops - (1)
######################################################################################
module "protections-ubuntu-desk1" {
  scope             = local.scope.victim
  source            = "../modules/aws/base-vm"
  description       = local.description.linux-ubuntu
  platform          = local.platform.linux-ubuntu
  snapshot_required = true
  get_password_data = false

  #   ami_id            = module.amis.windows-desktop-11
  ami_id            = local.amis["gigano"]
  iam_role          = local.roles.cwagent-policy
  instance_type     = local.instance-type-medium
  availability_zone = var.aws-region-az

  name               = local.protections-vms.ubuntu-desk1.vm-name
  hostname           = local.protections-vms.ubuntu-desk1.hostname
  subnet_id          = aws_subnet.protections-desktops.id
  private_ip         = local.protections-ips.ubuntu-desk1
  security_group_ids = tolist(local.protections-security-groups-to-apply)
  disk_size          = local.disk-size.ubuntu-desk
  disk_type          = local.standard-disk

  admin_username       = var.admin_username
  admin_password       = var.admin_password
  key_name             = aws_key_pair.ssh-key-pair.key_name
  ssh_private_key_path = var.ssh_private_key_path
  tags                 = merge(local.protections-tags, { Scenario = local.scenario_value_by_instance["protections-ubuntu-desk1"] })
}

resource "ansible_host" "protections-ubuntu-desk1" {
  name   = "protections-ubuntu-desk1"
  groups = toset([local.scope.victim, local.context.protections, local.ansible_groups.linux-ubuntu, local.ansible_groups.domain-protections])

  variables = {
    ansible_host = module.protections-ubuntu-desk1.ip
    hostname     = module.protections-ubuntu-desk1.hostname
    fqdn         = module.protections-ubuntu-desk1.hostname
  }
}

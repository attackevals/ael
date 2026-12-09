# _________________________ DETECTION VPC ON-PREM VMs __________________________________________________________________
#  DMZ Subnet [3]:
#   - Exchange Server     (Windows Server 2025)
#   - SSO/IdP Server      (Ubuntu Noble)
# ______________________________________________________________________________________________________________________

locals {

  detections-dmz-ips = {
    exchange-srv1 = cidrhost(local.detections-cidr-dmz, 100)
    sso-srv1      = cidrhost(local.detections-cidr-dmz, 101)
    guac-srv1     = cidrhost(local.detections-cidr-dmz, 103)
    # web-srv1      = cidrhost(local.detections-cidr-dmz, 102)
  }

  detections-dmz-vms = {
    exchange-srv1 = {
      vm-name  = "${local.name-prefix}-${local.context.detections}-dmz-${local.machine-names.exchange-srv1}"
      hostname = "mammoth"
    }
    sso-srv1 = {
      vm-name  = "${local.name-prefix}-${local.context.detections}-dmz-${local.machine-names.sso-srv1}"
      hostname = "giantsloth"
    }
    # web-srv1 = {
    #   vm-name  = "${local.name-prefix}-${local.context.detections}-dmz-${local.machine-names.web-srv1}"
    #   hostname = "arctodus"
    # }
    guac-srv1 = {
      vm-name  = "${local.name-prefix}-${local.context.detections}-dmz-${local.machine-names.guac-srv1}"
      hostname = "iguanadon"
    }
  }
}

######################################################################################
# SECURITY GROUP
######################################################################################
resource "aws_security_group" "detections-dmz" {
  name_prefix = local.detections-sg-name
  description = local.detections-dmz.sg-description
  vpc_id      = aws_vpc.detections.id

  # self rule
  ingress {
    from_port = 0
    to_port   = 0
    protocol  = "-1"
    self      = true
  }

  # prefix lists rule
  ingress {
    from_port       = 0
    to_port         = 0
    protocol        = "-1"
    prefix_list_ids = local.detections_dmz_prefix_lists
  }

  lifecycle {
    create_before_destroy = true
  }

  depends_on = [aws_vpc.detections]

  tags = merge(local.detections-tags, {
    Name        = local.detections-sg-dmz-name
    Description = local.detections-dmz.sg-description
  })
}

######################################################################################
## [VICTIM - DMZ] Exchange Server - (1)
######################################################################################
module "detections-dmz-exchange-srv1" {
  scope             = local.scope.victim
  source            = "../modules/aws/base-vm-win"
  description       = local.description.exchange
  platform          = local.platform.win-srv
  snapshot_required = true
  get_password_data = false

  # ami_id            = module.amis.windows-server-2025
  ami_id            = local.amis["mammoth"]
  iam_role          = local.roles.cwagent-policy
  instance_type     = local.instance-type-large
  availability_zone = var.aws-region-az

  name               = local.detections-dmz-vms.exchange-srv1.vm-name
  hostname           = local.detections-dmz-vms.exchange-srv1.hostname
  subnet_id          = aws_subnet.detections-dmz.id
  private_ip         = local.detections-dmz-ips.exchange-srv1
  security_group_ids = tolist(local.detections-dmz-security-groups-to-apply)
  key_name           = aws_key_pair.ssh-key-pair.key_name
  disk_size          = local.disk-size.mail-srv
  disk_type          = local.standard-disk
  tags               = merge(local.detections-tags, { Scenario = local.scenario_value_by_instance["detections-dmz-exchange-srv1"] })

  admin_username       = var.admin_username
  admin_password       = var.admin_password
  ssh_private_key_path = var.ssh_private_key_path
}

resource "ansible_host" "detections-dmz-exchange-srv1" {
  name   = "detections-dmz-exchange-srv1"
  groups = toset([local.scope.victim, local.context.detections, local.ansible_groups.win-server, local.ansible_groups.win-mail, local.ansible_groups.domain-detections])

  variables = {
    ansible_host = module.detections-dmz-exchange-srv1.ip
    hostname     = module.detections-dmz-exchange-srv1.hostname
    fqdn         = module.detections-dmz-exchange-srv1.hostname
  }
}

######################################################################################
## [VICTIM - DMZ] SSO/IdP Server - (1)
######################################################################################
module "detections-dmz-sso-srv1" {
  scope             = local.scope.victim
  source            = "../modules/aws/base-vm"
  description       = local.description.sso
  platform          = local.platform.sso
  snapshot_required = true
  get_password_data = false

  #   ami_id            = module.amis.linux-ubuntu-noble
  ami_id            = local.amis["giantsloth"]
  iam_role          = local.roles.cwagent-policy
  instance_type     = local.instance-type-large
  availability_zone = var.aws-region-az

  name               = local.detections-dmz-vms.sso-srv1.vm-name
  hostname           = local.detections-dmz-vms.sso-srv1.hostname
  subnet_id          = aws_subnet.detections-dmz.id
  private_ip         = local.detections-dmz-ips.sso-srv1
  security_group_ids = tolist(local.detections-dmz-security-groups-to-apply)
  key_name           = aws_key_pair.ssh-key-pair.key_name
  disk_size          = local.disk-size.sso-srv
  disk_type          = local.standard-disk
  admin_username     = var.admin_username
  admin_password     = var.admin_password
  tags               = merge(local.detections-tags, { Scenario = local.scenario_value_by_instance["detections-dmz-sso-srv1"] })
}

resource "ansible_host" "detections-dmz-sso-srv1" {
  name   = "detections-dmz-sso-srv1"
  groups = toset([local.scope.victim, local.context.detections, local.ansible_groups.linux-cloud, local.ansible_groups.linux-ubuntu, local.ansible_groups.linux-docker, local.ansible_groups.linux-sso, local.ansible_groups.domain-detections])

  variables = {
    ansible_host = module.detections-dmz-sso-srv1.ip
    hostname     = module.detections-dmz-sso-srv1.hostname
    fqdn         = module.detections-dmz-sso-srv1.hostname
    aws_provider = local.detections-cloud-account-id
  }
}

# ##########zz############################################################################
# ## [VICTIM - DMZ] Web Server - (1)
# ######################################################################################
# module "detections-dmz-web-srv1" {
#   scope             = local.scope.victim
#   source            = "../modules/aws/base-vm"
#   description       = local.description.web
#   platform          = local.platform.web
#   snapshot_required = true
#   get_password_data = false
#
#   #   ami_id            = module.amis.linux-ubuntu-noble
#   ami_id            = local.amis["arctodus"]
#   iam_role          = local.roles.cwagent-policy
#   instance_type     = local.instance-type-large
#   availability_zone = var.aws-region-az
#
#   name               = local.detections-dmz-vms.web-srv1.vm-name
#   hostname           = local.detections-dmz-vms.web-srv1.hostname
#   subnet_id          = aws_subnet.detections-dmz.id
#   private_ip         = local.detections-dmz-ips.web-srv1
#   security_group_ids = tolist(local.detections-dmz-security-groups-to-apply)
#   key_name           = aws_key_pair.ssh-key-pair.key_name
#   disk_size          = local.disk-size.web-srv
#   disk_type          = local.standard-disk
#   admin_username     = var.admin_username
#   admin_password     = var.admin_password
#   tags               = local.detections-tags
# }
#
# resource "ansible_host" "detections-dmz-web-srv1" {
#   name   = "detections-dmz-web-srv1"
#   groups = toset([local.scope.victim, local.context.detections, local.ansible_groups.linux-ubuntu, local.ansible_groups.linux-docker, local.ansible_groups.linux-apache, local.ansible_groups.domain-detections])
#
#   variables = {
#     ansible_host = module.detections-dmz-web-srv1.ip
#     hostname     = module.detections-dmz-web-srv1.hostname
#     fqdn         = module.detections-dmz-web-srv1.hostname
#     aws_provider = data.aws_caller_identity.default.account_id
#   }
# }

######################################################################################
## [VICTIM - DMZ] Guac Server - (1)
######################################################################################
module "detections-dmz-guac-srv1" {
  scope             = local.scope.victim
  source            = "../modules/aws/base-vm"
  description       = local.description.guac
  platform          = local.platform.guac
  snapshot_required = true
  get_password_data = false

  #   ami_id            = module.amis.linux-ubuntu-noble
  ami_id            = local.amis["iguanadon"]
  iam_role          = local.roles.cwagent-policy
  instance_type     = local.instance-type-large
  availability_zone = var.aws-region-az

  name               = local.detections-dmz-vms.guac-srv1.vm-name
  hostname           = local.detections-dmz-vms.guac-srv1.hostname
  subnet_id          = aws_subnet.detections-dmz.id
  private_ip         = local.detections-dmz-ips.guac-srv1
  security_group_ids = tolist(local.detections-dmz-security-groups-to-apply)
  key_name           = aws_key_pair.ssh-key-pair.key_name
  disk_size          = local.disk-size.guac-srv
  disk_type          = local.standard-disk
  admin_username     = var.admin_username
  admin_password     = var.admin_password
  tags               = merge(local.detections-tags, { Scenario = local.scenario_value_by_instance["detections-dmz-guac-srv1"] })
}

resource "ansible_host" "detections-dmz-guac-srv1" {
  name   = "detections-dmz-guac-srv1"
  groups = toset([local.scope.victim, local.context.detections, local.ansible_groups.linux-ubuntu, local.ansible_groups.linux-docker, local.ansible_groups.linux-guacamole, local.ansible_groups.domain-detections])

  variables = {
    ansible_host = module.detections-dmz-guac-srv1.ip
    hostname     = module.detections-dmz-guac-srv1.hostname
    fqdn         = module.detections-dmz-guac-srv1.hostname
    aws_provider = data.aws_caller_identity.default.account_id
  }
}

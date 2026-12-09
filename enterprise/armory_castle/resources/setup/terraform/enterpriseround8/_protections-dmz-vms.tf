# _________________________ PROTECTION VPC ON-PREM VMs _________________________________________________________________
#  DMZ Subnet [3]:
#   - Exchange Server     (Windows Server 2025)
#   - SSO/IdP Server      (Ubuntu Noble)
# ______________________________________________________________________________________________________________________

locals {

  protections-dmz-ips = {
    exchange-srv1 = cidrhost(local.protections-cidr-dmz, 100)
    sso-srv1      = cidrhost(local.protections-cidr-dmz, 101)
    guac-srv1     = cidrhost(local.protections-cidr-dmz, 103)
    # web-srv1      = cidrhost(local.protections-cidr-dmz, 102)
  }

  protections-dmz-vms = {
    exchange-srv1 = {
      vm-name  = "${local.name-prefix}-${local.context.protections}-dmz-${local.machine-names.exchange-srv1}"
      hostname = "mastodon"
    }
    sso-srv1 = {
      vm-name  = "${local.name-prefix}-${local.context.protections}-dmz-${local.machine-names.sso-srv1}"
      hostname = "sabertooth"
    }
    # web-srv1 = {
    #   vm-name  = "${local.name-prefix}-${local.context.protections}-dmz-${local.machine-names.web-srv1}"
    #   hostname = "toxodon"
    # }
    guac-srv1 = {
      vm-name  = "${local.name-prefix}-${local.context.protections}-dmz-${local.machine-names.guac-srv1}"
      hostname = "diplo"
    }
  }
}

######################################################################################
# SECURITY GROUP
######################################################################################
resource "aws_security_group" "protections-dmz" {
  name_prefix = local.protections-sg-name
  description = local.protections-dmz.sg-description
  vpc_id      = aws_vpc.protections.id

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
    prefix_list_ids = local.protections_dmz_prefix_lists
  }

  lifecycle {
    create_before_destroy = true
  }
  depends_on = [aws_vpc.protections]
  tags = merge(local.protections-tags, {
    Name        = local.protections-sg-dmz-name
    Description = local.protections-dmz.sg-description
  })
}

######################################################################################
## [VICTIM - DMZ] Exchange Server - (1)
######################################################################################
module "protections-dmz-exchange-srv1" {
  scope             = local.scope.victim
  source            = "../modules/aws/base-vm-win"
  description       = local.description.exchange
  platform          = local.platform.win-srv
  snapshot_required = true
  get_password_data = false

  # ami_id            = module.amis.windows-server-2025
  ami_id            = local.amis["mastodon"]
  iam_role          = local.roles.cwagent-policy
  instance_type     = local.instance-type-large
  availability_zone = var.aws-region-az

  name               = local.protections-dmz-vms.exchange-srv1.vm-name
  hostname           = local.protections-dmz-vms.exchange-srv1.hostname
  subnet_id          = aws_subnet.protections-dmz.id
  private_ip         = local.protections-dmz-ips.exchange-srv1
  security_group_ids = tolist(local.protections-dmz-security-groups-to-apply)
  key_name           = aws_key_pair.ssh-key-pair.key_name
  disk_size          = local.disk-size.mail-srv
  disk_type          = local.standard-disk
  tags               = merge(local.protections-tags, { Scenario = local.scenario_value_by_instance["protections-dmz-exchange-srv1"] })

  admin_username       = var.admin_username
  admin_password       = var.admin_password
  ssh_private_key_path = var.ssh_private_key_path
}

resource "ansible_host" "protections-dmz-exchange-srv1" {
  name   = "protections-dmz-exchange-srv1"
  groups = toset([local.scope.victim, local.context.protections, local.ansible_groups.win-server, local.ansible_groups.win-mail, local.ansible_groups.domain-protections])

  variables = {
    ansible_host = module.protections-dmz-exchange-srv1.ip
    hostname     = module.protections-dmz-exchange-srv1.hostname
    fqdn         = module.protections-dmz-exchange-srv1.hostname
  }
}

######################################################################################
## [VICTIM - DMZ] SSO/IdP Server - (1)
######################################################################################
module "protections-dmz-sso-srv1" {
  scope             = local.scope.victim
  source            = "../modules/aws/base-vm"
  description       = local.description.sso
  platform          = local.platform.sso
  snapshot_required = true
  get_password_data = false

  #   ami_id            = module.amis.linux-ubuntu-noble
  ami_id            = local.amis["sabertooth"]
  iam_role          = local.roles.cwagent-policy
  instance_type     = local.instance-type-large
  availability_zone = var.aws-region-az

  name               = local.protections-dmz-vms.sso-srv1.vm-name
  hostname           = local.protections-dmz-vms.sso-srv1.hostname
  subnet_id          = aws_subnet.protections-dmz.id
  private_ip         = local.protections-dmz-ips.sso-srv1
  security_group_ids = tolist(local.protections-dmz-security-groups-to-apply)
  key_name           = aws_key_pair.ssh-key-pair.key_name
  disk_size          = local.disk-size.sso-srv
  disk_type          = local.standard-disk
  admin_username     = var.admin_username
  admin_password     = var.admin_password
  tags               = merge(local.protections-tags, { Scenario = local.scenario_value_by_instance["protections-dmz-sso-srv1"] })
}

resource "ansible_host" "protections-dmz-sso-srv1" {
  name   = "protections-dmz-sso-srv1"
  groups = toset([local.scope.victim, local.context.protections, local.ansible_groups.linux-cloud, local.ansible_groups.linux-ubuntu, local.ansible_groups.linux-docker, local.ansible_groups.linux-sso, local.ansible_groups.domain-protections])

  variables = {
    ansible_host = module.protections-dmz-sso-srv1.ip
    hostname     = module.protections-dmz-sso-srv1.hostname
    fqdn         = module.protections-dmz-sso-srv1.hostname
    aws_provider = local.protections-cloud-account-id
  }
}

# ######################################################################################
# ## [VICTIM - DMZ] Web Server - (1)
# ######################################################################################
# module "protections-dmz-web-srv1" {
#   scope             = local.scope.victim
#   source            = "../modules/aws/base-vm"
#   description       = local.description.web
#   platform          = local.platform.web
#   snapshot_required = true
#   get_password_data = false
#
#   #   ami_id            = module.amis.linux-ubuntu-noble
#   ami_id            = local.amis["toxodon"]
#   iam_role          = local.roles.cwagent-policy
#   instance_type     = local.instance-type-large
#   availability_zone = var.aws-region-az
#
#   name               = local.protections-dmz-vms.web-srv1.vm-name
#   hostname           = local.protections-dmz-vms.web-srv1.hostname
#   subnet_id          = aws_subnet.protections-dmz.id
#   private_ip         = local.protections-dmz-ips.web-srv1
#   security_group_ids = tolist(local.protections-dmz-security-groups-to-apply)
#   key_name           = aws_key_pair.ssh-key-pair.key_name
#   disk_size          = local.disk-size.web-srv
#   disk_type          = local.standard-disk
#   admin_username     = var.admin_username
#   admin_password     = var.admin_password
#   tags               = local.protections-tags
# }

# resource "ansible_host" "protections-dmz-web-srv1" {
#   name   = "protections-dmz-web-srv1"
#   groups = toset([local.scope.victim, local.context.protections, local.ansible_groups.linux-ubuntu, local.ansible_groups.linux-docker, local.ansible_groups.linux-apache, local.ansible_groups.domain-protections])
#
#   variables = {
#     ansible_host = module.protections-dmz-web-srv1.ip
#     hostname     = module.protections-dmz-web-srv1.hostname
#     fqdn         = module.protections-dmz-web-srv1.hostname
#     aws_provider = data.aws_caller_identity.default.account_id
#   }
# }

######################################################################################
## [VICTIM - DMZ] Guac Server - (1)
######################################################################################
module "protections-dmz-guac-srv1" {
  scope             = local.scope.victim
  source            = "../modules/aws/base-vm"
  description       = local.description.guac
  platform          = local.platform.guac
  snapshot_required = true
  get_password_data = false

  #   ami_id            = module.amis.linux-ubuntu-noble
  ami_id            = local.amis["diplo"]
  iam_role          = local.roles.cwagent-policy
  instance_type     = local.instance-type-large
  availability_zone = var.aws-region-az

  name               = local.protections-dmz-vms.guac-srv1.vm-name
  hostname           = local.protections-dmz-vms.guac-srv1.hostname
  subnet_id          = aws_subnet.protections-dmz.id
  private_ip         = local.protections-dmz-ips.guac-srv1
  security_group_ids = tolist(local.protections-dmz-security-groups-to-apply)
  key_name           = aws_key_pair.ssh-key-pair.key_name
  disk_size          = local.disk-size.guac-srv
  disk_type          = local.standard-disk
  admin_username     = var.admin_username
  admin_password     = var.admin_password
  tags               = merge(local.protections-tags, { Scenario = local.scenario_value_by_instance["protections-dmz-guac-srv1"] })
}

resource "ansible_host" "protections-dmz-guac-srv1" {
  name   = "protections-dmz-guac-srv1"
  groups = toset([local.scope.victim, local.context.protections, local.ansible_groups.linux-ubuntu, local.ansible_groups.linux-docker, local.ansible_groups.linux-guacamole, local.ansible_groups.domain-protections])

  variables = {
    ansible_host = module.protections-dmz-guac-srv1.ip
    hostname     = module.protections-dmz-guac-srv1.hostname
    fqdn         = module.protections-dmz-guac-srv1.hostname
    aws_provider = data.aws_caller_identity.default.account_id
  }
}

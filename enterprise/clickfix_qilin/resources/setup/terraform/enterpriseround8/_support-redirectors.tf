locals {
  neutral-redirect1-cidr = "27.45.0.0/16"
  neutral-redirect2-cidr = "61.7.0.0/16"
  neutral-redirect3-cidr = "86.109.0.0/16"
  neutral-redirect4-cidr = "17.56.0.0/16"
  # neutral-redirect5-cidr = "90.67.0.0/16"

  redirect-ips = {
    redirect1-ip1 = cidrhost(local.neutral-redirect1-cidr, 12 * 256 + 9)    # Redirector 1's IP
    redirect1-ip2 = cidrhost(local.neutral-redirect1-cidr, 232 * 256 + 55)  # newdinocryolaboratories.com
    redirect1-ip3 = cidrhost(local.neutral-redirect1-cidr, 15 * 256 + 38)   # ingensolutionscorp.com
    redirect1-ip4 = cidrhost(local.neutral-redirect1-cidr, 99 * 256 + 108)  # dennishastheembryos.com
    redirect1-ip5 = cidrhost(local.neutral-redirect1-cidr, 54 * 256 + 133)  # nedrysprogrammerguide.com
    redirect1-ip6 = cidrhost(local.neutral-redirect1-cidr, 158 * 256 + 146) # evals-preflights.org

    redirect2-ip1 = cidrhost(local.neutral-redirect2-cidr, 12 * 256 + 8)    # Redirector 2's IP
    redirect2-ip2 = cidrhost(local.neutral-redirect2-cidr, 232 * 256 + 54)  # muldoonclevergirl.net
    redirect2-ip3 = cidrhost(local.neutral-redirect2-cidr, 15 * 256 + 37)   # drgrantdigsitefindings.com
    redirect2-ip4 = cidrhost(local.neutral-redirect2-cidr, 99 * 256 + 107)  # drhenrywubioengineeringblog.net
    redirect2-ip5 = cidrhost(local.neutral-redirect2-cidr, 54 * 256 + 132)  #
    redirect2-ip6 = cidrhost(local.neutral-redirect2-cidr, 158 * 256 + 145) #

    redirect3-ip1 = cidrhost(local.neutral-redirect3-cidr, 12 * 256 + 7)    # Redirector 3's IP
    redirect3-ip2 = cidrhost(local.neutral-redirect3-cidr, 232 * 256 + 53)  # trexishungryforinfo.com
    redirect3-ip3 = cidrhost(local.neutral-redirect3-cidr, 15 * 256 + 36)   # youdidntsaythemagicword.net
    redirect3-ip4 = cidrhost(local.neutral-redirect3-cidr, 99 * 256 + 106)  # johnhammondmemoirs.net
    redirect3-ip5 = cidrhost(local.neutral-redirect3-cidr, 54 * 256 + 131)  #
    redirect3-ip6 = cidrhost(local.neutral-redirect3-cidr, 158 * 256 + 144) #

    redirect4-ip1 = cidrhost(local.neutral-redirect4-cidr, 12 * 256 + 6)    # Redirector 4's IP
    redirect4-ip2 = cidrhost(local.neutral-redirect4-cidr, 232 * 256 + 52)  #
    redirect4-ip3 = cidrhost(local.neutral-redirect4-cidr, 15 * 256 + 35)   #
    redirect4-ip4 = cidrhost(local.neutral-redirect4-cidr, 99 * 256 + 105)  #
    redirect4-ip5 = cidrhost(local.neutral-redirect4-cidr, 54 * 256 + 130)  #
    redirect4-ip6 = cidrhost(local.neutral-redirect4-cidr, 158 * 256 + 143) #
  }

  redirect-vms = {
    redirect-srv1 = {
      vm-name  = "${local.name-prefix}-${local.context.neutral}-${local.machine-names.redirect1}"
      hostname = "microraptor"
    }
    redirect-srv2 = {
      vm-name  = "${local.name-prefix}-${local.context.neutral}-${local.machine-names.redirect2}"
      hostname = "picoraptor"
    }
    redirect-srv3 = {
      vm-name  = "${local.name-prefix}-${local.context.neutral}-${local.machine-names.redirect3}"
      hostname = "nanoraptor"
    }
    redirect-srv4 = {
      vm-name  = "${local.name-prefix}-${local.context.neutral}-${local.machine-names.redirect4}"
      hostname = "milliraptor"
    }
  }
}


######################################################################################
## [EXTERNAL] Ubuntu Redirectors
######################################################################################
module "redirect-srv1" {
  source            = "../modules/aws/base-vm"
  description       = "${local.description.redirect} (1)"
  platform          = local.platform.redirect
  snapshot_required = false
  scope             = local.scope.internal

  # ami_id   = module.amis.linux-ubuntu-noble
  ami_id   = local.amis["microraptor"]
  iam_role = local.roles.cwagent-policy
  name     = local.redirect-vms.redirect-srv1.vm-name
  hostname = local.redirect-vms.redirect-srv1.hostname

  subnet_id          = aws_subnet.neutral-redirect1.id
  private_ip         = local.redirect-ips.redirect1-ip1
  private_ips        = tolist([local.redirect-ips.redirect1-ip2, local.redirect-ips.redirect1-ip3])
  security_group_ids = tolist(local.neutral-security-groups-to-apply)
  key_name           = aws_key_pair.ssh-key-pair.key_name
  disk_size          = local.disk-size.redirect
  disk_type          = local.standard-disk
  instance_type      = local.instance-type-extra-small
  availability_zone  = var.aws-region-az
  admin_username     = var.admin_username
  admin_password     = var.admin_password
  tags               = local.support-tags
}

resource "aws_network_interface" "redirect1-b" {
  subnet_id         = aws_subnet.neutral-redirect1.id
  private_ips       = tolist([local.redirect-ips.redirect1-ip4, local.redirect-ips.redirect1-ip5, local.redirect-ips.redirect1-ip6])
  security_groups   = tolist(local.neutral-security-groups-to-apply)
  source_dest_check = false
  attachment {
    instance     = module.redirect-srv1.instance.id
    device_index = 1
  }
  depends_on = [module.redirect-srv1.instance]
  tags       = local.support-tags
}

resource "ansible_host" "redirect-srv1" {
  name   = "redirect-srv1"
  groups = toset([local.scope.internal, local.context.support, local.ansible_groups.redirectors, local.ansible_groups.linux-ubuntu])
  variables = {
    ansible_host = module.redirect-srv1.ip
    hostname     = module.redirect-srv1.hostname
    fqdn         = module.redirect-srv1.hostname
    cidr         = local.neutral-redirect1-cidr
    ip2          = local.redirect-ips.redirect1-ip2
    ip3          = local.redirect-ips.redirect1-ip3
    ip4          = local.redirect-ips.redirect1-ip4
    ip5          = local.redirect-ips.redirect1-ip5
    ip6          = local.redirect-ips.redirect1-ip6
  }
}

######################################################################################

module "redirect-srv2" {
  source            = "../modules/aws/base-vm"
  description       = "${local.description.redirect} (2)"
  platform          = local.platform.redirect
  snapshot_required = false
  scope             = local.scope.internal

  #   ami_id   = module.amis.linux-ubuntu-noble
  ami_id   = local.amis["picoraptor"]
  iam_role = local.roles.cwagent-policy
  name     = local.redirect-vms.redirect-srv2.vm-name
  hostname = local.redirect-vms.redirect-srv2.hostname

  subnet_id          = aws_subnet.neutral-redirect2.id
  private_ip         = local.redirect-ips.redirect2-ip1
  private_ips        = tolist([local.redirect-ips.redirect2-ip2, local.redirect-ips.redirect2-ip3])
  security_group_ids = tolist(local.neutral-security-groups-to-apply)
  key_name           = aws_key_pair.ssh-key-pair.key_name
  disk_size          = local.disk-size.redirect
  disk_type          = local.standard-disk
  instance_type      = local.instance-type-extra-small
  availability_zone  = var.aws-region-az
  admin_username     = var.admin_username
  admin_password     = var.admin_password
  tags               = local.support-tags
}

resource "aws_network_interface" "redirect2-b" {
  subnet_id         = aws_subnet.neutral-redirect2.id
  private_ips       = tolist([local.redirect-ips.redirect2-ip4, local.redirect-ips.redirect2-ip5, local.redirect-ips.redirect2-ip6])
  security_groups   = tolist(local.neutral-security-groups-to-apply)
  source_dest_check = false
  attachment {
    instance     = module.redirect-srv2.instance.id
    device_index = 1
  }
  depends_on = [module.redirect-srv2.instance]
  tags       = local.support-tags
}

resource "ansible_host" "redirect-srv2" {
  name   = "redirect-srv2"
  groups = toset([local.scope.internal, local.context.support, local.ansible_groups.redirectors, local.ansible_groups.linux-ubuntu])
  variables = {
    ansible_host = module.redirect-srv2.ip
    hostname     = module.redirect-srv2.hostname
    fqdn         = module.redirect-srv2.hostname
    cidr         = local.neutral-redirect2-cidr
    ip2          = local.redirect-ips.redirect2-ip2
    ip3          = local.redirect-ips.redirect2-ip3
    ip4          = local.redirect-ips.redirect2-ip4
    ip5          = local.redirect-ips.redirect2-ip5
    ip6          = local.redirect-ips.redirect2-ip6
  }
}


######################################################################################
module "redirect-srv3" {
  source            = "../modules/aws/base-vm"
  description       = "${local.description.redirect} (3)"
  platform          = local.platform.redirect
  snapshot_required = false
  scope             = local.scope.internal

  #   ami_id   = module.amis.linux-ubuntu-noble
  ami_id   = local.amis["nanoraptor"]
  iam_role = local.roles.cwagent-policy
  name     = local.redirect-vms.redirect-srv3.vm-name
  hostname = local.redirect-vms.redirect-srv3.hostname

  subnet_id          = aws_subnet.neutral-redirect3.id
  private_ip         = local.redirect-ips.redirect3-ip1
  private_ips        = tolist([local.redirect-ips.redirect3-ip2, local.redirect-ips.redirect3-ip3])
  security_group_ids = tolist(local.neutral-security-groups-to-apply)
  key_name           = aws_key_pair.ssh-key-pair.key_name
  disk_size          = local.disk-size.redirect
  disk_type          = local.standard-disk
  instance_type      = local.instance-type-extra-small
  availability_zone  = var.aws-region-az
  admin_username     = var.admin_username
  admin_password     = var.admin_password
  tags               = local.support-tags
}

resource "aws_network_interface" "redirect3-b" {
  subnet_id         = aws_subnet.neutral-redirect3.id
  private_ips       = tolist([local.redirect-ips.redirect3-ip4, local.redirect-ips.redirect3-ip5, local.redirect-ips.redirect3-ip6])
  security_groups   = tolist(local.neutral-security-groups-to-apply)
  source_dest_check = false
  attachment {
    instance     = module.redirect-srv3.instance.id
    device_index = 1
  }
  depends_on = [module.redirect-srv3.instance]
  tags       = local.support-tags
}

resource "ansible_host" "redirect-srv3" {
  name   = "redirect-srv3"
  groups = toset([local.scope.internal, local.context.support, local.ansible_groups.redirectors, local.ansible_groups.linux-ubuntu])
  variables = {
    ansible_host = module.redirect-srv3.ip
    hostname     = module.redirect-srv3.hostname
    fqdn         = module.redirect-srv3.hostname
    cidr         = local.neutral-redirect3-cidr
    ip2          = local.redirect-ips.redirect3-ip2
    ip3          = local.redirect-ips.redirect3-ip3
    ip4          = local.redirect-ips.redirect3-ip4
    ip5          = local.redirect-ips.redirect3-ip5
    ip6          = local.redirect-ips.redirect3-ip6
  }
}

######################################################################################
module "redirect-srv4" {
  source            = "../modules/aws/base-vm"
  description       = "${local.description.redirect} (4)"
  platform          = local.platform.redirect
  snapshot_required = false
  scope             = local.scope.internal

  #   ami_id   = module.amis.linux-ubuntu-noble
  ami_id   = local.amis["milliraptor"]
  iam_role = local.roles.cwagent-policy
  name     = local.redirect-vms.redirect-srv4.vm-name
  hostname = local.redirect-vms.redirect-srv4.hostname

  subnet_id          = aws_subnet.neutral-redirect4.id
  private_ip         = local.redirect-ips.redirect4-ip1
  private_ips        = tolist([local.redirect-ips.redirect4-ip2, local.redirect-ips.redirect4-ip3])
  security_group_ids = tolist(local.neutral-security-groups-to-apply)
  key_name           = aws_key_pair.ssh-key-pair.key_name
  disk_size          = local.disk-size.redirect
  disk_type          = local.standard-disk
  instance_type      = local.instance-type-extra-small
  availability_zone  = var.aws-region-az
  admin_username     = var.admin_username
  admin_password     = var.admin_password
  tags               = local.support-tags
}

resource "aws_network_interface" "redirect4-b" {
  subnet_id         = aws_subnet.neutral-redirect4.id
  private_ips       = tolist([local.redirect-ips.redirect4-ip4, local.redirect-ips.redirect4-ip5, local.redirect-ips.redirect4-ip6])
  security_groups   = tolist(local.neutral-security-groups-to-apply)
  source_dest_check = false
  attachment {
    instance     = module.redirect-srv4.instance.id
    device_index = 1
  }
  depends_on = [module.redirect-srv4.instance]
  tags       = local.support-tags
}

resource "ansible_host" "redirect-srv4" {
  name   = "redirect-srv4"
  groups = toset([local.scope.internal, local.context.support, local.ansible_groups.redirectors, local.ansible_groups.linux-ubuntu])
  variables = {
    ansible_host = module.redirect-srv4.ip
    hostname     = module.redirect-srv4.hostname
    fqdn         = module.redirect-srv4.hostname
    cidr         = local.neutral-redirect4-cidr
    ip2          = local.redirect-ips.redirect4-ip2
    ip3          = local.redirect-ips.redirect4-ip3
    ip4          = local.redirect-ips.redirect4-ip4
    ip5          = local.redirect-ips.redirect4-ip5
    ip6          = local.redirect-ips.redirect4-ip6
  }
}

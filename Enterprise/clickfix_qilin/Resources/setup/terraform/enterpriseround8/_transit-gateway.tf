locals {
  shared-tgw-name              = "${local.name-prefix}-tgw"
  shared-tgw-desc              = "TGW ${local.name-prefix}"
  shared-tgwa-detections-name  = "${local.shared-tgw-name}-tgwa-detections"
  shared-tgwa-protections-name = "${local.shared-tgw-name}-tgwa-protections"
  shared-tgwa-neutral-name     = "${local.shared-tgw-name}-tgwa-neutral"
}

resource "aws_vpc_dhcp_options" "dns_resolver" {
  domain_name_servers = [module.dns-srv1.ip]
}

resource "aws_ec2_transit_gateway" "main" {
  description                        = local.shared-tgw-desc
  auto_accept_shared_attachments     = "enable"
  security_group_referencing_support = "enable"

  # Add DNS support and VPN ECMP support
  dns_support      = "enable"
  vpn_ecmp_support = "enable"

  tags = merge(module.defaults.tags, { Name = local.shared-tgw-name })
}

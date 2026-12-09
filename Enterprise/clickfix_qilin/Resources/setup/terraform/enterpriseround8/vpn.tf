locals {

  detections_cloud_option_cidr  = local.enable_cloud ? lookup(local.cloud_option_cidrs, "detections_cloud", null) : null
  protections_option_cidr       = local.enable_protections ? local.protections-cidr : null
  protections_cloud_option_cidr = local.enable_protections && local.enable_cloud ? lookup(local.cloud_option_cidrs, "protections_cloud", null) : null

  # support
  _vpn_internal_cidrs = [
    aws_vpc.neutral.cidr_block,
    aws_subnet.neutral-support.cidr_block,
    aws_subnet.neutral-redirect1.cidr_block,
    aws_subnet.neutral-redirect2.cidr_block,
    aws_subnet.neutral-redirect3.cidr_block,
    aws_subnet.neutral-redirect4.cidr_block,
  ]

  # All but protections-cloud
  vpn_allowed_cidrs = concat(
    local._vpn_internal_cidrs,
    compact([
      local.detections-cidr, #
      local.protections_option_cidr,
      local.detections_cloud_option_cidr
    ]),
  )

  # All but detections
  vpn_target_cidrs = concat(
    local._vpn_internal_cidrs,
    compact([
      local.detections_cloud_option_cidr,
      local.protections_option_cidr,
      local.protections_cloud_option_cidr #
    ])
  )
}

## openvpn
module "openvpn-client" {
  source            = "../modules/aws/vpn-client"
  name              = local.name-prefix
  organization_name = var.vendor
  cidr              = local.openvpn-cidr

  target_subnet_id  = aws_subnet.vpn.id
  subnet_ids        = [aws_subnet.vpn.id]
  vpc_id            = aws_vpc.detections.id
  security_group_id = aws_security_group.detections.id

  allowed_cidr_ranges = tolist(toset(local.vpn_allowed_cidrs))
  target_cidr_blocks  = tolist(toset(local.vpn_target_cidrs))

  split_tunnel = true
  depends_on   = [aws_security_group.detections]
  tags         = merge(module.defaults.tags, { Name : local.detections-vpn-name })
}

## create security group ingress rule to allow traffic tagged with vpn security group access to victim
resource "aws_vpc_security_group_ingress_rule" "main" {
  security_group_id            = aws_security_group.detections.id
  referenced_security_group_id = module.openvpn-client.vpn_security_group_id
  ip_protocol                  = "-1"
}

# if output, terraform will include this in destroy plan
output "vpn-assoc" {
  value = module.openvpn-client.vpn_network_assoc
}

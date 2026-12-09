# Outbound prefix list reference (in AWS)
data "aws_ec2_managed_prefix_list" "outbound" {
  name = "er6-egress-allowed-dev-list"
  #   name = "${var.category}-egress-allowed-dev-list"
}

locals {
  enable_cloud       = fileexists("${path.module}/_transit-gateway-cloud.tf")
  enable_protections = fileexists("${path.module}/_protections-network.tf")

  optional_plists = {
    protections       = local.enable_protections ? lookup(local.protections_option_prefix_lists, "protections", null) : null
    detections_cloud  = local.enable_cloud ? lookup(local.cloud_option_prefix_lists, "detections_cloud", null) : null
    protections_cloud = (local.enable_cloud && local.enable_protections) ? lookup(local.cloud_option_prefix_lists, "protections_cloud", null) : null
  }

  # map of enabled prefix lists
  optional_plist_map = merge(
    local.enable_protections ? {
      protections = local.protections_option_prefix_lists["protections"]
    } : {},

    local.enable_cloud ? {
      detections_cloud = local.cloud_option_prefix_lists["detections_cloud"]
    } : {},

    (local.enable_cloud && local.enable_protections) ? {
      protections_cloud = local.cloud_option_prefix_lists["protections_cloud"]
    } : {}
  )

  # list of enabled prefix lists
  optional_plist_list = values(local.optional_plist_map)
}


locals {

  # [Detections] rtb & rtb-public
  detections_prefix_lists = merge(
    {
      neutral         = aws_ec2_managed_prefix_list.neutral.id
      neutral_support = aws_ec2_managed_prefix_list.neutral_support.id
    },
    local.optional_plist_map,
  )

  # [Detections] sg ingress
  detections_allowed_prefix_lists = concat(
    [
      aws_ec2_managed_prefix_list.neutral.id,
      aws_ec2_managed_prefix_list.neutral_support.id,
      aws_ec2_managed_prefix_list.detections.id,
      aws_ec2_managed_prefix_list.vpn.id,
    ],
    local.optional_plist_list
  )

  # [Detections / DMZ] sg ingress
  detections_dmz_prefix_lists = [
    aws_ec2_managed_prefix_list.neutral.id,
    aws_ec2_managed_prefix_list.neutral_support.id,
    aws_ec2_managed_prefix_list.detections.id,
  ]

  # ---------------------------------------------------------------

  # [Protections] rtb & rtb-public
  protections_prefix_lists = merge(
    {
      neutral         = aws_ec2_managed_prefix_list.neutral.id
      neutral_support = aws_ec2_managed_prefix_list.neutral_support.id
      detections      = aws_ec2_managed_prefix_list.detections.id
    },
    # filter for cloud options
    { for k, v in local.optional_plist_map : k => v if endswith(k, "_cloud") },
  )

  # [Protections] sg ingress
  protections_allowed_prefix_lists = [
    aws_ec2_managed_prefix_list.neutral.id,
    aws_ec2_managed_prefix_list.neutral_support.id,
    aws_ec2_managed_prefix_list.detections.id,
    aws_ec2_managed_prefix_list.protections.id,
  ]

  # [Protections / DMZ] sg ingress
  protections_dmz_prefix_lists = concat(
    [
      aws_ec2_managed_prefix_list.neutral.id,
      aws_ec2_managed_prefix_list.neutral_support.id,
      aws_ec2_managed_prefix_list.detections.id,
      aws_ec2_managed_prefix_list.protections.id,
      aws_ec2_managed_prefix_list.vpn.id,
    ],
    # same filter if needed:
    [for k, v in local.optional_plists : v if v != null && endswith(k, "_cloud")]
  )

  # ---------------------------------------------------------------

  # rtb & rtb-public
  neutral_support_prefix_lists = merge(
    {
      neutral    = aws_ec2_managed_prefix_list.neutral.id
      detections = aws_ec2_managed_prefix_list.detections.id
    },
    local.optional_plist_map
  )

  # rtb & rtb-public
  neutral_prefix_lists = merge(
    {
      neutral_support = aws_ec2_managed_prefix_list.neutral_support.id
      detections      = aws_ec2_managed_prefix_list.detections.id
    },
    local.optional_plist_map
  )

  # sg ingress
  neutral_allowed_prefix_lists = values(local.neutral_prefix_lists)
}

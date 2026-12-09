locals {
  ### INTERNET ON
  neutral-security-groups-to-apply         = tolist([aws_security_group.neutral.id, aws_security_group.allow-outbound-neutral.id])
  detections-security-groups-to-apply      = tolist([aws_security_group.detections.id, aws_security_group.allow-outbound-detections.id])
  detections-dmz-security-groups-to-apply  = tolist([aws_security_group.detections-dmz.id, aws_security_group.allow-outbound-detections.id])
  protections-security-groups-to-apply     = local.protections-sgs-to-allow     #tolist([aws_security_group.protections.id, aws_security_group.allow-outbound-protections.id])
  protections-dmz-security-groups-to-apply = local.protections-dmz-sgs-to-allow #tolist([aws_security_group.protections-dmz.id, aws_security_group.allow-outbound-protections.id])

  ### INTERNET OFF
  # neutral-security-groups-to-apply = tolist([aws_security_group.neutral.id, aws_security_group.block-outbound-neutral.id])
  # detections-security-groups-to-apply = tolist([aws_security_group.detections.id, aws_security_group.block-outbound-detections.id])
  # detections-dmz-security-groups-to-apply = tolist([aws_security_group.detections-dmz.id, aws_security_group.block-outbound-detections.id])
  # protections-security-groups-to-apply     = local.protections-sgs-to-block #tolist([aws_security_group.protections.id, aws_security_group.allow-outbound-protections.id])
  # protections-dmz-security-groups-to-apply = local.protections-dmz-sgs-to-block #tolist([aws_security_group.protections-dmz.id, aws_security_group.allow-outbound-protections.id])

}

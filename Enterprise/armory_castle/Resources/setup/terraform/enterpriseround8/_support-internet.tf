# _____________________________________________________________________________________
#
# INTERNAL NETWORKING
#
# _____________________________________________________________________________________

resource "aws_vpc_security_group_ingress_rule" "neutral_allowed_self_ingress" {
  security_group_id = aws_security_group.neutral.id

  description                  = "Allow all traffic within self security group"
  from_port                    = -1
  to_port                      = -1
  ip_protocol                  = "-1"
  referenced_security_group_id = aws_security_group.neutral.id
}

resource "aws_vpc_security_group_ingress_rule" "neutral_prefix_list_ingress" {
  count = length(local.neutral_allowed_prefix_lists)

  security_group_id = aws_security_group.neutral.id
  description       = "Allow all inbound traffic from prefix list ${local.neutral_allowed_prefix_lists[count.index]}"
  from_port         = -1
  to_port           = -1
  ip_protocol       = "-1"
  prefix_list_id    = local.neutral_allowed_prefix_lists[count.index]
  depends_on        = [local.optional_plist_map]
}

resource "aws_vpc_security_group_egress_rule" "neutral_egress" {
  security_group_id = aws_security_group.neutral.id
  description       = "Allow all outbound traffic"
  from_port         = -1
  to_port           = -1
  ip_protocol       = "-1"
  cidr_ipv4         = "0.0.0.0/0"
}

resource "aws_security_group" "allow-outbound-neutral" {
  name_prefix = "${local.neutral-sg-name}-outbound-attacker-allow"
  description = local.neutral-sg-description
  vpc_id      = aws_vpc.neutral.id
}
resource "aws_security_group_rule" "outbound-allow-neutral" {
  from_port = 0
  to_port   = 0
  protocol  = "-1"

  # block internet except for managed prefix list destinations
  cidr_blocks       = ["0.0.0.0/0"]
  security_group_id = aws_security_group.allow-outbound-neutral.id
  type              = "egress"
}

resource "aws_security_group" "block-outbound-neutral" {
  name_prefix = "${local.neutral-sg-name}-outbound-attacker-block"
  description = local.neutral-sg-description
  vpc_id      = aws_vpc.neutral.id
}
resource "aws_security_group_rule" "outbound-lockdown-neutral" {
  from_port = 0
  to_port   = 0
  protocol  = "-1"

  # block internet except for managed prefix list destinations
  prefix_list_ids   = [data.aws_ec2_managed_prefix_list.outbound.id]
  security_group_id = aws_security_group.block-outbound-neutral.id
  type              = "egress"
}

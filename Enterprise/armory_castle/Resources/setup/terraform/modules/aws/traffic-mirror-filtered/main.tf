##################################################################################################################
# Create mirror target
##################################################################################################################

# Create traffic mirror target on subnet
resource "aws_ec2_traffic_mirror_target" "target" {
  description                       = "Mirror target attached"
  network_interface_id              = var.target_nic_id
  gateway_load_balancer_endpoint_id = var.target_gateway_load_balancer_endpoint_id
  tags = merge(var.tags, {
    Name : var.name
    Description : "Mirror target attached"
    TargetID : var.target_nic_id != null ? var.target_nic_id : var.target_gateway_load_balancer_endpoint_id
  })
}

# Create traffic mirror filter
resource "aws_ec2_traffic_mirror_filter" "filter" {
  description      = "traffic mirror filter"
  network_services = ["amazon-dns"]
  tags             = merge(var.tags, { Name : local.filter_name })
}

###### Ingress filter rules
## Ingress filter rule for inbound traffic from Vic1
resource "aws_ec2_traffic_mirror_filter_rule" "inbound_rule_100" {
  description              = "Vic1 lateral allowed"
  traffic_mirror_filter_id = aws_ec2_traffic_mirror_filter.filter.id
  rule_action              = "accept"
  traffic_direction        = "ingress"
  rule_number              = 100
  source_cidr_block        = "10.55.0.0/19"
  destination_cidr_block   = "10.55.0.0/19"
}

## Ingress filter rule for inbound traffic from Vic2
resource "aws_ec2_traffic_mirror_filter_rule" "inbound_rule_200" {
  description              = "Vic2 lateral allowed"
  traffic_mirror_filter_id = aws_ec2_traffic_mirror_filter.filter.id
  rule_number              = 200
  rule_action              = "accept"
  traffic_direction        = "ingress"
  source_cidr_block        = "10.111.0.0/19"
  destination_cidr_block   = "10.111.0.0/19"
}

## Ingress filter rule for inbound traffic from Vic3
resource "aws_ec2_traffic_mirror_filter_rule" "inbound_rule_300" {
  description              = "Vic3 lateral allowed"
  traffic_mirror_filter_id = aws_ec2_traffic_mirror_filter.filter.id
  rule_number              = 300
  rule_action              = "accept"
  traffic_direction        = "ingress"
  source_cidr_block        = "10.222.0.0/19"
  destination_cidr_block   = "10.222.0.0/19"
}

## Ingress filter rule reject non traffic
resource "aws_ec2_traffic_mirror_filter_rule" "inbound_rule_400" {
  description              = "Reject not Vic1 Vic2 Vic3 lateral"
  traffic_mirror_filter_id = aws_ec2_traffic_mirror_filter.filter.id
  rule_number              = 400
  rule_action              = "reject"
  traffic_direction        = "ingress"
  source_cidr_block        = "0.0.0.0/0"
  destination_cidr_block   = "0.0.0.0/0"
}

###### Egress filter rules
## Egress filter rule for outbound traffic to Vic1
resource "aws_ec2_traffic_mirror_filter_rule" "outbound_rule_100" {
  description              = "Vic1 lateral allowed"
  traffic_mirror_filter_id = aws_ec2_traffic_mirror_filter.filter.id
  rule_number              = 100
  rule_action              = "accept"
  traffic_direction        = "egress"
  source_cidr_block        = "10.55.0.0/19"
  destination_cidr_block   = "10.55.0.0/19"
}

## Egress filter rule for outbound traffic to Vic2
resource "aws_ec2_traffic_mirror_filter_rule" "outbound_rule_200" {
  description              = "Vic2 lateral allowed"
  traffic_mirror_filter_id = aws_ec2_traffic_mirror_filter.filter.id
  rule_number              = 200
  rule_action              = "accept"
  traffic_direction        = "egress"
  source_cidr_block        = "10.111.0.0/19"
  destination_cidr_block   = "10.111.0.0/19"
}

## Egress filter rule for outbound traffic to Vic3
resource "aws_ec2_traffic_mirror_filter_rule" "outbound_rule_300" {
  description              = "Vic3 lateral allowed"
  traffic_mirror_filter_id = aws_ec2_traffic_mirror_filter.filter.id
  rule_number              = 300
  rule_action              = "accept"
  traffic_direction        = "egress"
  source_cidr_block        = "10.222.0.0/19"
  destination_cidr_block   = "10.222.0.0/19"
}

## Egress filter rule reject non traffic
resource "aws_ec2_traffic_mirror_filter_rule" "outbound_rule_400" {
  description              = "Reject not Vic1 Vic2 Vic3 lateral"
  traffic_mirror_filter_id = aws_ec2_traffic_mirror_filter.filter.id
  rule_number              = 400
  rule_action              = "reject"
  traffic_direction        = "egress"
  source_cidr_block        = "0.0.0.0/0"
  destination_cidr_block   = "0.0.0.0/0"
}

##################################################################################################################
# Create mirror sessions
##################################################################################################################

# Attach traffic mirror filter to interface
# LOOP - Create traffic mirror sessions
resource "aws_ec2_traffic_mirror_session" "session" {
  count                    = length(var.interface_ids)
  description              = "Traffic Mirror Session for ${var.interface_ids[count.index].name}"
  network_interface_id     = var.interface_ids[count.index].network_interface_id
  traffic_mirror_target_id = aws_ec2_traffic_mirror_target.target.id
  traffic_mirror_filter_id = aws_ec2_traffic_mirror_filter.filter.id
  session_number           = var.session_number

  tags = merge(var.tags, {
    Name : "${var.interface_ids[count.index].name}-tmt-eni"
    Hostname : var.interface_ids[count.index].name
    instance-id : var.interface_ids[count.index].network_interface_id
  })
}

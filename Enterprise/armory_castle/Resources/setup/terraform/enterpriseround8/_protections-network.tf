# _____________________________________________________________________________________
#
# Protections NETWORKING
#
# _____________________________________________________________________________________

locals {
  protections-vpc-name     = "${local.name-prefix}-protections-vpc"
  protections-sub-name     = "${local.name-prefix}-protections-subnet"
  protections-sg-name      = "${local.name-prefix}-protections-sg"
  protections-sg-dmz-name  = "${local.name-prefix}-protections-dmz-sg"
  protections-igw-name     = "${local.name-prefix}-protections-igw"
  protections-nat-name     = "${local.name-prefix}-protections-nat"
  protections-eip-name     = "${local.name-prefix}-protections-nat-eip"
  protections-rtb-name     = "${local.name-prefix}-protections-rtb"
  protections-rtb-pub-name = "${local.name-prefix}-protections-public-rtb"

  protections-cidr-dmz  = cidrsubnet(local.protections-cidr, 8, 2) # 10.26.2.0/24
  protections-cidr-srv  = cidrsubnet(local.protections-cidr, 8, 3) # 10.26.3.0/24
  protections-cidr-desk = cidrsubnet(local.protections-cidr, 8, 4) # 10.26.4.0/24

  # protections-cidr              = "${local.protections-cidr-prefix}.0.0/16"
  protections-vpc-description = "[${local.evals-round}] Protections Range"
  protections-sg-description  = "[${local.evals-round}] Protections Range Security Group"

  protections-servers = {
    vpc-cidr        = local.protections-cidr-srv
    subnet-cidr     = cidrsubnet(local.protections-cidr-srv, 1, 0) # Split /24 into /25
    sub-name        = "${local.protections-sub-name}-srv"
    sub-description = "[${local.evals-round}] Protections Servers Subnet"
    sg-description  = "[${local.evals-round}] Protections Servers Security Group"
    sg-name         = "${local.protections-sg-name}-jump"
  }

  protections-dmz = {
    vpc-cidr        = local.protections-cidr-dmz
    subnet-cidr     = cidrsubnet(local.protections-cidr-dmz, 1, 0) # Split /24 into /25
    sub-name        = "${local.protections-sub-name}-dmz"
    sub-description = "[${local.evals-round}] Protections DMZ Subnet"
    sg-description  = "[${local.evals-round}] Protections DMZ Security Group"
  }

  protections-desktops = {
    vpc-cidr        = local.protections-cidr-desk
    subnet-cidr     = cidrsubnet(local.protections-cidr-desk, 1, 0) # Split /24 into /25
    sub-name        = "${local.protections-sub-name}-desk"
    sub-description = "[${local.evals-round}] Protections Desktops Subnet"
    sg-description  = "[${local.evals-round}] Protections Desktops Security Group"
  }

  protections-nat-sub = {
    vpc-cidr        = local.protections-nat-cidr
    subnet-cidr     = cidrsubnet(local.protections-nat-cidr, 2, 0)
    nat-ip          = cidrhost(cidrsubnet(local.protections-nat-cidr, 2, 0), 64)
    sub-name        = "${local.protections-sub-name}-nat"
    sub-description = "[${local.evals-round}] NAT Subnet"
    sg-description  = "[${local.evals-round}] NAT Security Group"
  }

  protections-tgw-sub = {
    sub-cidr        = local.protections-tgw-cidr
    sub-name        = "${local.detections-sub-name}-tgw"
    sub-description = "[${local.evals-round}] Detections TGW Subnet"
    sg-description  = "[${local.evals-round}] Detections TGW Security Group"
  }

  # prefix lists
  protections_prefix_list_entries = [
    [local.protections-servers.vpc-cidr, local.protections-servers.sub-description],
    [local.protections-dmz.vpc-cidr, local.protections-dmz.sub-description],
    [local.protections-desktops.vpc-cidr, local.protections-desktops.sub-description],
    [local.protections-tgw-sub.sub-cidr, local.protections-tgw-sub.sub-description]
  ]

  ## Internet ON/OFF
  protections-sgs-to-allow     = tolist([aws_security_group.protections.id, aws_security_group.allow-outbound-protections.id])
  protections-dmz-sgs-to-allow = tolist([aws_security_group.protections-dmz.id, aws_security_group.allow-outbound-protections.id])
  protections-sgs-to-block     = tolist([aws_security_group.protections.id, aws_security_group.block-outbound-protections.id])
  protections-dmz-sgs-to-block = tolist([aws_security_group.protections-dmz.id, aws_security_group.block-outbound-protections.id])

  protections_option_prefix_lists = { #### SEE: _all_prefix_lists.tf
    protections = aws_ec2_managed_prefix_list.protections.id
  }
  cloud_transit_gateway_attachment_id = aws_ec2_transit_gateway_vpc_attachment.protections-tgwa.id
}

# ------------------------------------------------------------------------------------
# [Protections] Prefix Lists
# ------------------------------------------------------------------------------------
resource "aws_ec2_managed_prefix_list" "protections" {
  provider       = aws.default
  name           = "Protections prefix list for routing [${var.vendor}]"
  address_family = "IPv4"
  max_entries    = length(local.protections_prefix_list_entries)

  dynamic "entry" {
    for_each = local.protections_prefix_list_entries
    content {
      cidr        = entry.value[0]
      description = entry.value[1]
    }
  }

  tags = merge(local.protections-tags, {
    Name = "Protections Prefix List"
  })
}

######################################################################################
# [Protections] VPC
######################################################################################
resource "aws_vpc" "protections" {
  cidr_block           = local.protections-cidr
  enable_dns_hostnames = true
  enable_dns_support   = true

  tags = merge(local.protections-tags, {
    Name        = local.protections-vpc-name,
    Description = local.protections-vpc-description
  })
  lifecycle {
    ignore_changes = [tags, tags_all]
  }
}

# associate CIDRs with VPC
resource "aws_vpc_ipv4_cidr_block_association" "protections-nat-cidr" {
  cidr_block = local.protections-nat-sub.vpc-cidr
  vpc_id     = aws_vpc.protections.id
}

resource "aws_vpc_ipv4_cidr_block_association" "protections-tgw-cidr" {
  cidr_block = local.protections-tgw-sub.sub-cidr
  vpc_id     = aws_vpc.protections.id
}

# ------------------------------------------------------------------------------------
## [Protections] SUBNETS
### Servers Subnet
resource "aws_subnet" "protections-servers" {
  vpc_id            = aws_vpc.protections.id
  cidr_block        = local.protections-servers.subnet-cidr
  availability_zone = var.aws-region-az
  tags              = merge(local.protections-tags, { Name = local.protections-servers.sub-name, Description = local.protections-servers.sub-description })
}

### Desktops Subnet
resource "aws_subnet" "protections-desktops" {
  vpc_id            = aws_vpc.protections.id
  cidr_block        = local.protections-desktops.subnet-cidr
  availability_zone = var.aws-region-az
  tags              = merge(local.protections-tags, { Name = local.protections-desktops.sub-name, Description = local.protections-desktops.sub-description })
}

### DMZ Subnet
resource "aws_subnet" "protections-dmz" {
  #   vpc_id            = aws_vpc_ipv4_cidr_block_association.dmz-cidr.vpc_id ## <-- recommended per: https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/subnet - Subnets In Secondary VPC CIDR Blocks section
  vpc_id            = aws_vpc.protections.id
  cidr_block        = local.protections-dmz.subnet-cidr
  availability_zone = var.aws-region-az
  tags              = merge(local.protections-tags, { Name = local.protections-dmz.sub-name, Description = local.protections-dmz.sub-description })
}

## NAT Subnet
resource "aws_subnet" "protections-nat" {
  vpc_id            = aws_vpc_ipv4_cidr_block_association.protections-nat-cidr.vpc_id ## <-- recommended per: https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/subnet - Subnets In Secondary VPC CIDR Blocks section
  cidr_block        = local.protections-nat-sub.subnet-cidr
  availability_zone = var.aws-region-az
  tags              = merge(local.protections-tags, { Name = local.protections-nat-sub.sub-name, Description = local.protections-nat-sub.sub-description })
}

## TGW Attachment Subnet
resource "aws_subnet" "protections-tgw" {
  vpc_id            = aws_vpc_ipv4_cidr_block_association.protections-tgw-cidr.vpc_id
  cidr_block        = local.protections-tgw-sub.sub-cidr
  availability_zone = var.aws-region-az
  tags              = merge(local.protections-tags, { Name = local.protections-tgw-sub.sub-name, Description = local.protections-tgw-sub.sub-description })
}

# ------------------------------------------------------------------------------------
# INTERNET GATEWAY
resource "aws_internet_gateway" "protections-igw" {
  vpc_id = aws_vpc.protections.id
  tags   = merge(local.protections-tags, { Name = local.protections-igw-name, Internet = local.scope.victim })

}

# ------------------------------------------------------------------------------------
# NAT GATEWAY
resource "aws_eip" "protections-nat-eip" {
  # NOTE: Do not use network_interface to associate aws_eip to aws_nat_gateway
  associate_with_private_ip = local.protections-nat-sub.nat-ip

  public_ipv4_pool = "amazon"
  domain           = "vpc"
  depends_on       = [aws_internet_gateway.protections-igw]
  tags             = merge(local.protections-tags, { Name = local.protections-eip-name })
}

# Create NAT gateway
resource "aws_nat_gateway" "protections-nat" {
  allocation_id = aws_eip.protections-nat-eip.id
  subnet_id     = aws_subnet.protections-nat.id
  depends_on    = [aws_internet_gateway.protections-igw]
  tags          = merge(local.protections-tags, { Name = local.protections-nat-name, Internet = local.scope.victim })
}

# --------------------------------------------------------------------------------------
# Route tables
# --------------------------------------------------------------------------------------
# Private (default)
resource "aws_route_table" "protections-rtb" {
  vpc_id = aws_vpc.protections.id

  dynamic "route" {
    for_each = local.protections_prefix_lists
    content {
      destination_prefix_list_id = route.value
      transit_gateway_id         = aws_ec2_transit_gateway.main.id
    }
  }

  # ALL TRAFFIC --> NAT
  route {
    cidr_block     = local.egress-cidr
    nat_gateway_id = aws_nat_gateway.protections-nat.id
  }
  tags = merge(local.protections-tags, { Name = local.protections-rtb-name })
}

# Public
resource "aws_route_table" "protections-rtb-public" {
  vpc_id = aws_vpc.protections.id

  dynamic "route" {
    for_each = local.protections_prefix_lists
    content {
      destination_prefix_list_id = route.value
      transit_gateway_id         = aws_ec2_transit_gateway.main.id
    }
  }
  # NAT TRAFFIC --> IGW
  route {
    cidr_block = local.egress-cidr
    gateway_id = aws_internet_gateway.protections-igw.id
  }
  depends_on = [aws_ec2_transit_gateway.main]
  tags       = merge(local.protections-tags, { Name = local.protections-rtb-pub-name, Internet = local.scope.victim })
}

# --------------------------------------------------------------------------------------
# Route table associations (subnet-level)
# --------------------------------------------------------------------------------------
# servers - private
resource "aws_route_table_association" "protections-srv-rtba" {
  subnet_id      = aws_subnet.protections-servers.id
  route_table_id = aws_route_table.protections-rtb.id
}

# desktops - private
resource "aws_route_table_association" "protections-desk-rtba" {
  subnet_id      = aws_subnet.protections-desktops.id
  route_table_id = aws_route_table.protections-rtb.id
}

# dmz
resource "aws_route_table_association" "protections-dmz-rtba" {
  subnet_id      = aws_subnet.protections-dmz.id
  route_table_id = aws_route_table.protections-rtb.id
}

# tgw - private
resource "aws_route_table_association" "protections-tgw-rtba" {
  subnet_id      = aws_subnet.protections-tgw.id
  route_table_id = aws_route_table.protections-rtb.id
}

# PUBLIC **
resource "aws_route_table_association" "protections-nat-rtba" {
  subnet_id      = aws_subnet.protections-nat.id
  route_table_id = aws_route_table.protections-rtb-public.id
}

######################################################################################
# SECURITY GROUP
######################################################################################
resource "aws_security_group" "protections" {
  name_prefix = local.protections-sg-name
  description = local.protections-sg-description
  vpc_id      = aws_vpc.protections.id

  lifecycle {
    create_before_destroy = true
  }

  tags = merge(local.protections-tags, {
    Name        = local.protections-sg-name
    Description = local.protections-sg-description
  })
  depends_on = [aws_vpc.protections]
}

resource "aws_vpc_security_group_ingress_rule" "protections_self_ingress" {
  security_group_id            = aws_security_group.protections.id
  description                  = "Allow all inbound traffic from self"
  from_port                    = -1
  to_port                      = -1
  ip_protocol                  = "-1"
  referenced_security_group_id = aws_security_group.protections.id
}

resource "aws_vpc_security_group_ingress_rule" "protections_dmz_ingress" {
  security_group_id            = aws_security_group.protections.id
  description                  = "Allow all inbound traffic from dmz"
  from_port                    = -1
  to_port                      = -1
  ip_protocol                  = "-1"
  referenced_security_group_id = aws_security_group.protections-dmz.id
}

resource "aws_vpc_security_group_ingress_rule" "protections_prefix_list_ingress" {
  count = length(local.protections_allowed_prefix_lists)

  security_group_id = aws_security_group.protections.id
  description       = "Allow all inbound traffic from prefix list ${local.protections_allowed_prefix_lists[count.index]}"
  from_port         = -1
  to_port           = -1
  ip_protocol       = "-1"
  prefix_list_id    = local.protections_allowed_prefix_lists[count.index]
}

resource "aws_vpc_security_group_egress_rule" "protections_allow_all_outbound" {
  security_group_id = aws_security_group.protections.id
  description       = "Allow all outbound traffic"
  ip_protocol       = "-1"
  cidr_ipv4         = "0.0.0.0/0"
  from_port         = -1
  to_port           = -1
}

######################################################################################
# INTERNET
######################################################################################
resource "aws_security_group" "allow-outbound-protections" {
  name_prefix = "${local.protections-sg-name}-outbound-protections-allow"
  description = local.detections-sg-description
  vpc_id      = aws_vpc.protections.id
}

resource "aws_security_group" "block-outbound-protections" {
  name_prefix = "${local.protections-sg-name}-outbound-protections-block"
  description = local.detections-sg-description
  vpc_id      = aws_vpc.protections.id
}

resource "aws_security_group_rule" "outbound-allow-protections" {
  from_port = 0
  to_port   = 0
  protocol  = "-1"

  # block internet except for managed prefix list destinations
  cidr_blocks       = ["0.0.0.0/0"]
  security_group_id = aws_security_group.allow-outbound-protections.id
  type              = "egress"
}

resource "aws_security_group_rule" "outbound-lockdown-protections" {
  from_port = 0
  to_port   = 0
  protocol  = "-1"

  # block internet except for managed prefix list destinations
  prefix_list_ids   = [data.aws_ec2_managed_prefix_list.outbound.id]
  security_group_id = aws_security_group.block-outbound-protections.id
  type              = "egress"
}

######################################################################################
# TGW ATTACHMENT
######################################################################################
resource "aws_ec2_transit_gateway_vpc_attachment" "protections-tgwa" {
  subnet_ids         = [aws_subnet.protections-tgw.id]
  transit_gateway_id = aws_ec2_transit_gateway.main.id
  vpc_id             = aws_vpc.protections.id
  tags               = merge(module.defaults.tags, { Name = local.shared-tgwa-protections-name })
  lifecycle {
    create_before_destroy = true
  }
}

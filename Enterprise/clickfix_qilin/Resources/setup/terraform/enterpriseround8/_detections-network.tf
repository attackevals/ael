# ______________________________________________________________________________________________________________________
# VICTIM NETWORKING
# ______________________________________________________________________________________________________________________

locals {
  detections-vpc-name        = "${local.name-prefix}-detections-vpc"
  detections-sub-name        = "${local.name-prefix}-detections-subnet"
  detections-sg-name         = "${local.name-prefix}-detections-sg"
  detections-sg-dmz-name     = "${local.name-prefix}-detections-dmz-sg"
  detections-igw-name        = "${local.name-prefix}-detections-igw"
  detections-nat-name        = "${local.name-prefix}-detections-nat"
  detections-vpn-name        = "${local.name-prefix}-detections-vpn"
  detections-eip-name        = "${local.name-prefix}-detections-nat-eip"
  detections-rtb-name        = "${local.name-prefix}-detections-rtb"
  detections-rtb-pub-name    = "${local.name-prefix}-detections-public-rtb"
  detections-vpc-description = "[${local.evals-round}] Detections Range"
  detections-sg-description  = "[${local.evals-round}] Detections Range Security Group"

  detections-cidr-dmz  = cidrsubnet(local.detections-cidr, 8, 2) # 10.55.2.0/24
  detections-cidr-srv  = cidrsubnet(local.detections-cidr, 8, 3) # 10.55.3.0/24
  detections-cidr-desk = cidrsubnet(local.detections-cidr, 8, 4) # 10.55.4.0/24

  detections-servers = {
    vpc-cidr        = local.detections-cidr-srv
    subnet-cidr     = cidrsubnet(local.detections-cidr-srv, 1, 0) # Split /24 into /25
    sub-name        = "${local.detections-sub-name}-srv"
    sub-description = "[${local.evals-round}] Detections Servers Subnet"
    sg-description  = "[${local.evals-round}] Detections Servers Security Group"
  }

  detections-desktops = {
    vpc-cidr        = local.detections-cidr-desk
    subnet-cidr     = cidrsubnet(local.detections-cidr-desk, 1, 0)
    sub-name        = "${local.detections-sub-name}-desk"
    sub-description = "[${local.evals-round}] Detections Desktops Subnet"
    sg-description  = "[${local.evals-round}] Detections Desktops Security Group"
  }

  detections-dmz = {
    vpc-cidr        = local.detections-cidr-dmz
    subnet-cidr     = cidrsubnet(local.detections-cidr-dmz, 1, 0)
    sub-name        = "${local.detections-sub-name}-dmz"
    sub-description = "[${local.evals-round}] Detections DMZ Subnet"
    sg-description  = "[${local.evals-round}] Detections DMZ Security Group"
  }

  detections-vpn-sub = {
    vpc-cidr        = local.detections-vpn-cidr
    subnet-cidr     = local.detections-vpn-cidr
    sub-name        = "${local.detections-sub-name}-vpn"
    sub-description = "[${local.evals-round}] VPN Subnet"
    sg-description  = "[${local.evals-round}] VPN Security Group"
  }

  detections-nat-sub = {
    vpc-cidr        = local.detections-nat-cidr
    subnet-cidr     = cidrsubnet(local.detections-nat-cidr, 2, 0)
    nat-ip          = cidrhost(cidrsubnet(local.detections-nat-cidr, 2, 0), 64)
    sub-name        = "${local.detections-sub-name}-nat"
    sub-description = "[${local.evals-round}] NAT Subnet"
    sg-description  = "[${local.evals-round}] NAT Security Group"
  }

  detections-tgw-sub = {
    sub-cidr        = local.detections-tgw-cidr
    sub-name        = "${local.detections-sub-name}-tgw"
    sub-description = "[${local.evals-round}] Detections TGW Subnet"
    sg-description  = "[${local.evals-round}] Detections TGW Security Group"
  }

  # prefix lists
  # to simplify managing/updating lists, simple array
  # format is [CIDR, Description]
  detections_prefix_list_entries = [
    [local.detections-servers.vpc-cidr, local.detections-servers.sub-description],
    [local.detections-desktops.vpc-cidr, local.detections-desktops.sub-description],
    [local.detections-dmz.vpc-cidr, local.detections-dmz.sub-description],
    [local.detections-vpn-sub.vpc-cidr, local.detections-vpn-sub.sub-description],
    [local.detections-tgw-sub.sub-cidr, local.detections-tgw-sub.sub-description],
  ]

  vpn_prefix_list_entries = [
    [local.detections-vpn-sub.vpc-cidr, local.detections-vpn-sub.sub-description],
  ]

}

# ------------------------------------------------------------------------------------
# [Detections] Prefix Lists
# ------------------------------------------------------------------------------------
resource "aws_ec2_managed_prefix_list" "detections" {
  provider       = aws.default
  name           = "Victim prefix list for routing [${var.vendor}]"
  address_family = "IPv4"
  max_entries    = length(local.detections_prefix_list_entries)

  dynamic "entry" {
    for_each = local.detections_prefix_list_entries
    content {
      cidr        = entry.value[0]
      description = entry.value[1]
    }
  }

  tags = merge(local.detections-tags, {
    Name = "Detections Prefix List"
  })
}

resource "aws_ec2_managed_prefix_list" "vpn" {
  # provider       = aws.default
  name           = "VPN prefix list for routing [${var.vendor}]"
  address_family = "IPv4"
  max_entries    = length(local.vpn_prefix_list_entries)

  dynamic "entry" {
    for_each = local.vpn_prefix_list_entries
    content {
      cidr        = entry.value[0]
      description = entry.value[1]
    }
  }

  tags = merge(local.detections-tags, {
    Name = "VPN Prefix List"
  })
}

######################################################################################
# [Detections] VPC
######################################################################################
resource "aws_vpc" "detections" {
  cidr_block           = local.detections-cidr
  enable_dns_hostnames = true
  enable_dns_support   = true

  tags = merge(local.detections-tags, {
    Name        = local.detections-vpc-name,
    Description = local.detections-vpc-description
  })
  lifecycle {
    ignore_changes = [tags, tags_all]
  }
}

resource "aws_vpc_dhcp_options_association" "dns_resolver_detections" {
  vpc_id          = aws_vpc.detections.id
  dhcp_options_id = aws_vpc_dhcp_options.dns_resolver.id
}

# associate CIDRs with VPC
resource "aws_vpc_ipv4_cidr_block_association" "nat-cidr" {
  cidr_block = local.detections-nat-sub.vpc-cidr
  vpc_id     = aws_vpc.detections.id
}

resource "aws_vpc_ipv4_cidr_block_association" "vpn-cidr" {
  cidr_block = local.detections-vpn-sub.vpc-cidr
  vpc_id     = aws_vpc.detections.id
}

resource "aws_vpc_ipv4_cidr_block_association" "tgw-cidr" {
  cidr_block = local.detections-tgw-sub.sub-cidr
  vpc_id     = aws_vpc.detections.id
}

# ------------------------------------------------------------------------------------
## [Detections] SUBNETS
### Detections - On-Prem Subnet 1 - Servers
resource "aws_subnet" "detections-servers" {
  vpc_id            = aws_vpc.detections.id
  cidr_block        = local.detections-servers.subnet-cidr
  availability_zone = var.aws-region-az
  tags              = merge(local.detections-tags, { Name = local.detections-servers.sub-name, Description = local.detections-servers.sub-description })
}

### Detections - On-Prem Subnet 2 - Desktops
resource "aws_subnet" "detections-desktops" {
  vpc_id            = aws_vpc.detections.id
  cidr_block        = local.detections-desktops.subnet-cidr
  availability_zone = var.aws-region-az
  tags              = merge(local.detections-tags, { Name = local.detections-desktops.sub-name, Description = local.detections-desktops.sub-description })
}

### Detections - DMZ Subnet
resource "aws_subnet" "detections-dmz" {
  #   vpc_id            = aws_vpc_ipv4_cidr_block_association.dmz-cidr.vpc_id ## <-- recommended per: https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/subnet - Subnets In Secondary VPC CIDR Blocks section
  vpc_id            = aws_vpc.detections.id
  cidr_block        = local.detections-dmz.subnet-cidr
  availability_zone = var.aws-region-az
  tags              = merge(local.detections-tags, { Name = local.detections-dmz.sub-name, Description = local.detections-dmz.sub-description })
}

## VICTIM - NAT Subnet
resource "aws_subnet" "detections-nat" {
  vpc_id            = aws_vpc_ipv4_cidr_block_association.nat-cidr.vpc_id ## <-- recommended per: https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/subnet - Subnets In Secondary VPC CIDR Blocks section
  cidr_block        = local.detections-nat-sub.subnet-cidr
  availability_zone = var.aws-region-az
  tags              = merge(local.detections-tags, { Name = local.detections-nat-sub.sub-name, Description = local.detections-nat-sub.sub-description })
}

## VICTIM - TGW Attachment Subnet
resource "aws_subnet" "detections-tgw" {
  vpc_id            = aws_vpc_ipv4_cidr_block_association.tgw-cidr.vpc_id
  cidr_block        = local.detections-tgw-sub.sub-cidr
  availability_zone = var.aws-region-az
  tags              = merge(local.detections-tags, { Name = local.detections-tgw-sub.sub-name, Description = local.detections-tgw-sub.sub-description })
}

## VICTIM - VPN (& CLIENT)
resource "aws_subnet" "vpn" {
  vpc_id            = aws_vpc_ipv4_cidr_block_association.vpn-cidr.vpc_id ## <-- recommended per: https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/subnet - Subnets In Secondary VPC CIDR Blocks section
  cidr_block        = local.detections-vpn-sub.subnet-cidr
  availability_zone = var.aws-region-az
  tags              = merge(local.detections-tags, { Name = local.detections-vpn-sub.sub-name, Description = local.detections-vpn-sub.sub-description })
}

# ------------------------------------------------------------------------------------
# INTERNET GATEWAY
resource "aws_internet_gateway" "detections-igw" {
  vpc_id = aws_vpc.detections.id
  tags   = merge(local.detections-tags, { Name = local.detections-igw-name, Internet = local.scope.victim })
}

# ------------------------------------------------------------------------------------
# NAT GATEWAY
resource "aws_eip" "detections-nat-eip" {
  # NOTE: Do not use network_interface to associate aws_eip to aws_nat_gateway
  associate_with_private_ip = local.detections-nat-sub.nat-ip

  public_ipv4_pool = "amazon"
  domain           = "vpc"
  depends_on       = [aws_internet_gateway.detections-igw]
  tags             = merge(local.detections-tags, { Name = local.detections-eip-name })
}

# Create NAT gateway
resource "aws_nat_gateway" "detections-nat" {
  allocation_id = aws_eip.detections-nat-eip.id
  subnet_id     = aws_subnet.detections-nat.id
  depends_on    = [aws_internet_gateway.detections-igw]
  tags          = merge(local.detections-tags, { Name = local.detections-nat-name, Internet = local.scope.victim })
}

# --------------------------------------------------------------------------------------

# --------------------------------------------------------------------------------------
# Route tables
# --------------------------------------------------------------------------------------
# Private (default)
resource "aws_route_table" "detections-rtb" {
  vpc_id = aws_vpc.detections.id

  # For detections-rtb
  dynamic "route" {
    for_each = local.detections_prefix_lists
    content {
      destination_prefix_list_id = route.value
      transit_gateway_id         = aws_ec2_transit_gateway.main.id
    }
  }

  # ALL TRAFFIC --> NAT
  route {
    cidr_block     = local.egress-cidr
    nat_gateway_id = aws_nat_gateway.detections-nat.id
  }
  tags = merge(local.detections-tags, { Name = local.detections-rtb-name })
}

# Public
resource "aws_route_table" "detections-rtb-public" {
  vpc_id = aws_vpc.detections.id

  # For detections-rtb
  dynamic "route" {
    for_each = local.detections_prefix_lists
    content {
      destination_prefix_list_id = route.value
      transit_gateway_id         = aws_ec2_transit_gateway.main.id
    }
  }

  # NAT TRAFFIC --> IGW
  route {
    cidr_block = local.egress-cidr
    gateway_id = aws_internet_gateway.detections-igw.id
  }

  tags = merge(local.detections-tags, { Name = local.detections-rtb-pub-name, Internet = local.scope.victim })
}

# --------------------------------------------------------------------------------------
# Route table associations (subnet-level)
# --------------------------------------------------------------------------------------
# servers - private
resource "aws_route_table_association" "detections-srv-rtba" {
  subnet_id      = aws_subnet.detections-servers.id
  route_table_id = aws_route_table.detections-rtb.id
}

# desktop - private
resource "aws_route_table_association" "detections-desk-rtba" {
  subnet_id      = aws_subnet.detections-desktops.id
  route_table_id = aws_route_table.detections-rtb.id
}

# dmz - private
resource "aws_route_table_association" "detections-dmz-rtba" {
  subnet_id      = aws_subnet.detections-dmz.id
  route_table_id = aws_route_table.detections-rtb.id
}

# tgw - private
resource "aws_route_table_association" "detections-tgw-rtba" {
  subnet_id      = aws_subnet.detections-tgw.id
  route_table_id = aws_route_table.detections-rtb.id
}

# nat - *PUBLIC*
resource "aws_route_table_association" "detections-nat-rtba" {
  subnet_id      = aws_subnet.detections-nat.id
  route_table_id = aws_route_table.detections-rtb-public.id
}

# vpn - private
resource "aws_route_table_association" "detections-vpn-rtba" {
  subnet_id      = aws_subnet.vpn.id
  route_table_id = aws_route_table.detections-rtb.id
}

######################################################################################
# SECURITY GROUP
######################################################################################
resource "aws_security_group" "detections" {
  name_prefix = local.detections-sg-name
  description = local.detections-sg-description
  vpc_id      = aws_vpc.detections.id

  lifecycle {
    create_before_destroy = true
  }

  tags = merge(local.detections-tags, {
    Name        = local.detections-sg-name
    Description = local.detections-sg-description
  })
  depends_on = [aws_vpc.detections]
}

resource "aws_vpc_security_group_ingress_rule" "detections_self_ingress" {
  security_group_id            = aws_security_group.detections.id
  description                  = "Allow all inbound traffic from self"
  from_port                    = -1
  to_port                      = -1
  ip_protocol                  = "-1"
  referenced_security_group_id = aws_security_group.detections.id
}

resource "aws_vpc_security_group_ingress_rule" "detections_dmz_ingress" {
  security_group_id            = aws_security_group.detections.id
  description                  = "Allow all inbound traffic from dmz"
  from_port                    = -1
  to_port                      = -1
  ip_protocol                  = "-1"
  referenced_security_group_id = aws_security_group.detections-dmz.id
}

resource "aws_vpc_security_group_ingress_rule" "detections_prefix_list_ingress" {
  count = length(local.detections_allowed_prefix_lists)

  security_group_id = aws_security_group.detections.id
  description       = "Allow all inbound traffic from prefix list ${local.detections_allowed_prefix_lists[count.index]}"
  from_port         = -1
  to_port           = -1
  ip_protocol       = "-1"
  prefix_list_id    = local.detections_allowed_prefix_lists[count.index]
  depends_on        = [local.optional_plist_map]
}

resource "aws_vpc_security_group_egress_rule" "detections_allow_all_outbound" {
  security_group_id = aws_security_group.detections.id
  description       = "Allow all outbound traffic"
  ip_protocol       = "-1"
  cidr_ipv4         = "0.0.0.0/0"
  from_port         = -1
  to_port           = -1
}

######################################################################################
# INTERNET
######################################################################################

resource "aws_security_group" "allow-outbound-detections" {
  name_prefix = "${local.detections-sg-name}-outbound-detections-allow"
  description = local.detections-sg-description
  vpc_id      = aws_vpc.detections.id
}

resource "aws_security_group" "block-outbound-detections" {
  name_prefix = "${local.detections-sg-name}-outbound-detections-block"
  description = local.detections-sg-description
  vpc_id      = aws_vpc.detections.id
}

resource "aws_security_group_rule" "outbound-allow-detections" {
  from_port = 0
  to_port   = 0
  protocol  = "-1"

  # block internet except for managed prefix list destinations
  cidr_blocks       = ["0.0.0.0/0"]
  security_group_id = aws_security_group.allow-outbound-detections.id
  type              = "egress"
}

resource "aws_security_group_rule" "outbound-lockdown-detections" {
  from_port = 0
  to_port   = 0
  protocol  = "-1"

  # block internet except for managed prefix list destinations
  prefix_list_ids   = [data.aws_ec2_managed_prefix_list.outbound.id]
  security_group_id = aws_security_group.block-outbound-detections.id
  type              = "egress"
}


######################################################################################
# TGW ATTACHMENT
######################################################################################
resource "aws_ec2_transit_gateway_vpc_attachment" "detections-tgwa" {
  vpc_id             = aws_vpc.detections.id
  subnet_ids         = [aws_subnet.detections-tgw.id]
  transit_gateway_id = aws_ec2_transit_gateway.main.id
  tags               = merge(module.defaults.tags, { Name = local.shared-tgwa-detections-name })
  lifecycle {
    create_before_destroy = true
  }
}

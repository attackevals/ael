# _____________________________________________________________________________________
#
# gray NETWORKING
#
# _____________________________________________________________________________________

locals {
  neutral-vpc-name         = "${local.name-prefix}-neutral-vpc"
  neutral-sub-name         = "${local.name-prefix}-neutral-sub"
  neutral-sub-name-support = "${local.name-prefix}-neutral-sub-support"
  neutral-sub-name-re1     = "${local.name-prefix}-neutral-sub-redirect1"
  neutral-sub-name-re2     = "${local.name-prefix}-neutral-sub-redirect2"
  neutral-sub-name-re3     = "${local.name-prefix}-neutral-sub-redirect3"
  neutral-sub-name-re4     = "${local.name-prefix}-neutral-sub-redirect4"
  neutral-nat-name         = "${local.name-prefix}-neutral-nat"
  neutral-eip-name         = "${local.name-prefix}-neutral-nat-eip"
  neutral-sg-name          = "${local.name-prefix}-neutral-sg"
  neutral-rtb-name         = "${local.name-prefix}-neutral-rtb"
  neutral-support-rtb-name = "${local.name-prefix}-neutral-support-rtb"
  neutral-igw-name         = "${local.name-prefix}-neutral-igw"
  neutral-tgw-name         = "${local.name-prefix}-neutral-tgw"

  neutral-vpc-description       = "[${local.evals-round}] Neutral Range"
  neutral-sg-description        = "[${local.evals-round}] Neutral Security Group"
  neutral-sub-description       = "[${local.evals-round}] Neutral Subnet"
  neutral-nat-description       = "[${local.evals-round}] Neutral NAT"
  neutral-support-description   = "[${local.evals-round}] Neutral Support"
  neutral-redirect1-description = "[${local.evals-round}] Neutral Redirect 1"
  neutral-redirect2-description = "[${local.evals-round}] Neutral Redirect 2"
  neutral-redirect3-description = "[${local.evals-round}] Neutral Redirect 3"
  neutral-redirect4-description = "[${local.evals-round}] Neutral Redirect 4"
  neutral-tgw-sub-description   = "[${local.evals-round}] Neutral TGW Subnet"
  neutral-tgw-description       = "[${local.evals-round}] Neutral TGW"

  neutral-subnet-cidr  = cidrsubnet(local.neutral-vpc-cidr, 8, 0)
  neutral-nat-sub-cidr = cidrsubnet(local.neutral-vpc-cidr, 8, 2)
  neutral-nat-ip       = cidrhost(cidrsubnet(local.neutral-vpc-cidr, 8, 1), 64)

  neutral_prefix_list_entries = [
    [local.neutral-vpc-cidr, local.neutral-vpc-description],
    [local.neutral-support-cidr, local.neutral-support-description],
    [local.neutral-redirect1-cidr, local.neutral-redirect1-description],
    [local.neutral-redirect2-cidr, local.neutral-redirect2-description],
    [local.neutral-redirect3-cidr, local.neutral-redirect3-description],
    [local.neutral-redirect4-cidr, local.neutral-redirect4-description],
  ]

  neutral_support_prefix_list_entries = [
    [local.neutral-support-cidr, local.neutral-support-description],
    [local.neutral-redirect1-cidr, local.neutral-redirect1-description],
    [local.neutral-redirect2-cidr, local.neutral-redirect2-description],
    [local.neutral-redirect3-cidr, local.neutral-redirect3-description],
    [local.neutral-redirect4-cidr, local.neutral-redirect4-description],
    [local.neutral-tgw-cidr, local.neutral-tgw-description],
  ]

  neutral_cidrs = {
    support   = local.neutral-support-cidr
    redirect1 = local.neutral-redirect1-cidr
    redirect2 = local.neutral-redirect2-cidr
    redirect3 = local.neutral-redirect3-cidr
    redirect4 = local.neutral-redirect4-cidr
    tgw       = local.neutral-tgw-cidr
  }
}

######################################################################################
# Prefix List for neutral
######################################################################################

resource "aws_ec2_managed_prefix_list" "neutral" {
  provider       = aws.default
  name           = "Neutral prefix list - [${var.vendor}]"
  address_family = "IPv4"
  max_entries    = length(local.neutral_prefix_list_entries)

  dynamic "entry" {
    for_each = local.neutral_prefix_list_entries
    content {
      cidr        = entry.value[0]
      description = entry.value[1]
    }
  }

  tags = merge(local.neutral-tags, { Name = "Neutral - [${var.vendor}]" })
}


resource "aws_ec2_managed_prefix_list" "neutral_support" {
  provider       = aws.default
  name           = "Neutral/Support prefix list - [${var.vendor}]"
  address_family = "IPv4"
  max_entries    = length(local.neutral_support_prefix_list_entries)

  dynamic "entry" {
    for_each = local.neutral_support_prefix_list_entries
    content {
      cidr        = entry.value[0]
      description = entry.value[1]
    }
  }
  tags = merge(local.neutral-tags, { Name = "Neutral/Support - [${var.vendor}]" })
}


######################################################################################
# VPC
######################################################################################
resource "aws_vpc" "neutral" {
  cidr_block           = local.neutral-vpc-cidr
  enable_dns_hostnames = true
  enable_dns_support   = true
  tags                 = merge(local.neutral-tags, { Name = local.neutral-vpc-name, Description = local.neutral-vpc-description })
  lifecycle {
    ignore_changes = [tags, tags_all]
  }
}

resource "aws_vpc_ipv4_cidr_block_association" "neutral_cidrs" {
  for_each   = local.neutral_cidrs
  vpc_id     = aws_vpc.neutral.id
  cidr_block = each.value

  lifecycle {
    create_before_destroy = true
  }
}

resource "aws_vpc_dhcp_options_association" "dns_resolver_neutral" {
  vpc_id          = aws_vpc.neutral.id
  dhcp_options_id = aws_vpc_dhcp_options.dns_resolver.id
}



# ------------------------------------------------------------------------------------
resource "aws_subnet" "neutral" {
  vpc_id            = aws_vpc.neutral.id
  cidr_block        = local.neutral-subnet-cidr
  availability_zone = var.aws-region-az
  tags              = merge(local.neutral-tags, { Name = local.neutral-sub-name, Description = local.neutral-sub-description })
  lifecycle {
    ignore_changes = [tags, tags_all]
  }
}

resource "aws_subnet" "neutral-nat" {
  vpc_id            = aws_vpc.neutral.id
  cidr_block        = local.neutral-nat-sub-cidr
  availability_zone = var.aws-region-az
  tags              = merge(local.neutral-tags, { Name = local.neutral-nat-name, Description = local.neutral-nat-description })
  lifecycle {
    ignore_changes = [tags, tags_all]
  }
}

resource "aws_subnet" "neutral-support" {
  vpc_id            = aws_vpc_ipv4_cidr_block_association.neutral_cidrs["support"].vpc_id
  cidr_block        = local.neutral-support-cidr
  availability_zone = var.aws-region-az
  tags              = merge(local.neutral-tags, { Name = local.neutral-sub-name-support, Description = local.neutral-sub-description })
}

resource "aws_subnet" "neutral-redirect1" {
  vpc_id            = aws_vpc_ipv4_cidr_block_association.neutral_cidrs["redirect1"].vpc_id
  cidr_block        = local.neutral-redirect1-cidr
  availability_zone = var.aws-region-az
  tags              = merge(local.neutral-tags, { Name = local.neutral-sub-name-re1, Description = local.neutral-sub-description })
}

resource "aws_subnet" "neutral-redirect2" {
  vpc_id            = aws_vpc_ipv4_cidr_block_association.neutral_cidrs["redirect2"].vpc_id
  cidr_block        = local.neutral-redirect2-cidr
  availability_zone = var.aws-region-az
  tags              = merge(local.neutral-tags, { Name = local.neutral-sub-name-re2, Description = local.neutral-sub-description })
}

resource "aws_subnet" "neutral-redirect3" {
  vpc_id            = aws_vpc_ipv4_cidr_block_association.neutral_cidrs["redirect3"].vpc_id
  cidr_block        = local.neutral-redirect3-cidr
  availability_zone = var.aws-region-az
  tags              = merge(local.neutral-tags, { Name = local.neutral-sub-name-re3, Description = local.neutral-sub-description })
}

resource "aws_subnet" "neutral-redirect4" {
  vpc_id            = aws_vpc_ipv4_cidr_block_association.neutral_cidrs["redirect4"].vpc_id
  cidr_block        = local.neutral-redirect4-cidr
  availability_zone = var.aws-region-az
  tags              = merge(local.neutral-tags, { Name = local.neutral-sub-name-re4, Description = local.neutral-sub-description })
}

resource "aws_subnet" "neutral-tgw" {
  vpc_id            = aws_vpc_ipv4_cidr_block_association.neutral_cidrs["tgw"].vpc_id
  cidr_block        = local.neutral-tgw-cidr
  availability_zone = var.aws-region-az
  tags              = merge(local.neutral-tags, { Name = local.neutral-tgw-name, Description = local.neutral-tgw-sub-description })
}

resource "aws_route_table_association" "neutral" {
  subnet_id      = aws_subnet.neutral.id
  route_table_id = aws_route_table.neutral-rtb.id
}

resource "aws_route_table_association" "neutral-nat" {
  subnet_id      = aws_subnet.neutral-nat.id
  route_table_id = aws_route_table.neutral-rtb-public.id
}

resource "aws_route_table_association" "neutral-support" {
  subnet_id      = aws_subnet.neutral-support.id
  route_table_id = aws_route_table.neutral-support-rtb.id
}

resource "aws_route_table_association" "neutral-redirect1" {
  subnet_id      = aws_subnet.neutral-redirect1.id
  route_table_id = aws_route_table.neutral-support-rtb.id
}

resource "aws_route_table_association" "neutral-redirect2" {
  subnet_id      = aws_subnet.neutral-redirect2.id
  route_table_id = aws_route_table.neutral-support-rtb.id
}

resource "aws_route_table_association" "neutral-redirect3" {
  subnet_id      = aws_subnet.neutral-redirect3.id
  route_table_id = aws_route_table.neutral-support-rtb.id
}

resource "aws_route_table_association" "neutral-redirect4" {
  subnet_id      = aws_subnet.neutral-redirect4.id
  route_table_id = aws_route_table.neutral-support-rtb.id
}

resource "aws_route_table_association" "neutral-tgw" {
  subnet_id      = aws_subnet.neutral-tgw.id
  route_table_id = aws_route_table.neutral-support-rtb.id
}

# ------------------------------------------------------------------------------------
# INTERNET GATEWAY
resource "aws_internet_gateway" "neutral-igw" {
  vpc_id = aws_vpc.neutral.id
  tags   = merge(local.neutral-tags, { Name = local.neutral-igw-name })
}

# NAT GATEWAY EIP
resource "aws_eip" "neutral-nat-eip" {
  # NOTE: Do not use network_interface to associate aws_eip to aws_nat_gateway
  associate_with_private_ip = local.neutral-nat-ip
  public_ipv4_pool          = "amazon"
  domain                    = "vpc"
  depends_on                = [aws_internet_gateway.neutral-igw]
  tags                      = merge(local.neutral-tags, { Name = local.neutral-eip-name })
}

# Create NAT gateway
resource "aws_nat_gateway" "neutral-nat" {
  allocation_id = aws_eip.neutral-nat-eip.id
  subnet_id     = aws_subnet.neutral-nat.id
  depends_on    = [aws_internet_gateway.neutral-igw]
  tags          = merge(local.neutral-tags, { Name = local.neutral-nat-name })
  lifecycle {
    ignore_changes = [tags, tags_all]
  }
}

# --------------------------------------------------------------------------------------
# Route tables
# --------------------------------------------------------------------------------------
# Private (default)
resource "aws_route_table" "neutral-rtb" {
  vpc_id = aws_vpc.neutral.id

  # For victim-rtb
  dynamic "route" {
    for_each = local.neutral_prefix_lists
    content {
      destination_prefix_list_id = route.value
      transit_gateway_id         = aws_ec2_transit_gateway.main.id
    }
  }

  # ALL TRAFFIC --> NAT
  route {
    cidr_block     = "0.0.0.0/0"
    nat_gateway_id = aws_nat_gateway.neutral-nat.id
  }
  tags = merge(local.neutral-tags, { Name = local.neutral-rtb-name })
}

# Public
resource "aws_route_table" "neutral-rtb-public" {
  vpc_id = aws_vpc.neutral.id

  # For victim-rtb
  dynamic "route" {
    for_each = local.neutral_prefix_lists
    content {
      destination_prefix_list_id = route.value
      transit_gateway_id         = aws_ec2_transit_gateway.main.id
    }
  }

  # NAT TRAFFIC --> IGW
  route {
    cidr_block = "0.0.0.0/0"
    gateway_id = aws_internet_gateway.neutral-igw.id
  }
  depends_on = [aws_ec2_transit_gateway.main]
  tags       = merge(local.neutral-tags, { Name = "${local.neutral-support-rtb-name}-public" })
}

# Private (default)
resource "aws_route_table" "neutral-support-rtb" {
  vpc_id = aws_vpc.neutral.id

  dynamic "route" {
    for_each = local.neutral_support_prefix_lists
    content {
      destination_prefix_list_id = route.value
      transit_gateway_id         = aws_ec2_transit_gateway.main.id
    }
  }

  # ALL TRAFFIC --> Attacker NAT
  route {
    cidr_block     = "0.0.0.0/0"
    nat_gateway_id = aws_nat_gateway.neutral-nat.id
  }

  tags = merge(local.neutral-tags, { Name = local.neutral-support-rtb-name })
}


# ######################################################################################
# # SECURITY GROUP
# ######################################################################################
resource "aws_security_group" "neutral" {
  name_prefix = local.neutral-sg-name
  description = local.neutral-sg-description
  vpc_id      = aws_vpc.neutral.id

  tags = merge(local.neutral-tags, {
    Name        = local.neutral-sg-name
    Description = local.neutral-sg-description
  })
}

######################################################################################
# TGW ATTACHMENT
######################################################################################
resource "aws_ec2_transit_gateway_vpc_attachment" "neutral-tgwa" {
  subnet_ids         = [aws_subnet.neutral-tgw.id]
  transit_gateway_id = aws_ec2_transit_gateway.main.id
  vpc_id             = aws_vpc.neutral.id
  tags               = merge(module.defaults.tags, { Name = local.shared-tgwa-neutral-name })
  lifecycle {
    create_before_destroy = true
  }
}

#-----------------------------------------------------------------------------------------------------------------------
# MacOS
#-----------------------------------------------------------------------------------------------------------------------
data "aws_ami" "macos-intel-ventura" {
  most_recent = true
  owners      = [local.owners.macos-arm-ventura]
  filter {
    name   = "architecture"
    values = ["x86_64_mac"]
  }
  filter {
    name   = "name"
    values = [local.name_query.macos-intel-ventura]
  }
  # add filter for hvm virtualization type (vs pv)
  filter {
    name   = "virtualization-type"
    values = ["hvm"]
  }
}

data "aws_ami" "macos-arm-sonoma" {
  most_recent = true
  owners      = [local.owners.macos-arm-sonoma]
  filter {
    name   = "architecture"
    values = ["arm64_mac"]
  }
  filter {
    name   = "name"
    values = [local.name_query.macos-arm-sonoma]
  }
  # add filter for hvm virtualization type (vs pv)
  filter {
    name   = "virtualization-type"
    values = ["hvm"]
  }
}

data "aws_ami" "macos-arm-ventura" {
  most_recent = true
  owners      = [local.owners.macos-arm-ventura]
  filter {
    name   = "architecture"
    values = ["arm64_mac"]
  }
  filter {
    name   = "name"
    values = [local.name_query.macos-arm-ventura]
  }
  # add filter for hvm virtualization type (vs pv)
  filter {
    name   = "virtualization-type"
    values = ["hvm"]
  }
}

# data "aws_ami" "macos-arm-monterrey" {
#   most_recent = true
#   owners      = [local.owners.macos-arm-monterrey]
#   filter {
#     name   = "architecture"
#     values = ["arm64_mac"]
#   }
#   filter {
#     name   = "name"
#     values = [local.name_query.macos-arm-monterrey]
#   }
# }

########################################################################################################################
# Outputs
output "macos-arm-sonoma" {
  value = coalesce(var.pin_macos_arm_sonoma, data.aws_ami.macos-arm-sonoma.id)
}

output "macos-arm-ventura" {
  value = coalesce(var.pin_macos_arm_ventura, data.aws_ami.macos-arm-ventura.id)
}

output "macos-intel-ventura" {
  value = coalesce(var.pin_macos_intel_ventura, data.aws_ami.macos-intel-ventura.id)
}

# output "macos-arm-monterrey" {
#   value = coalesce(var.pin_macos_arm_monterrey, data.aws_ami.macos-arm-monterrey.id)
# }

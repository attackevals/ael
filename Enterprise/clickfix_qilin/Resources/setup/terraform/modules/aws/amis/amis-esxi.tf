# VMWare vCenter
data "aws_ami" "vcenter" {
  most_recent = true
  owners      = [local.owners.esxi-vcenter]
  filter {
    name   = "name"
    values = [local.name_query.esxi-vcenter]
  }
  filter {
    name   = "architecture"
    values = ["x86_64"]
  }
  filter {
    name   = "virtualization-type"
    values = ["hvm"]
  }
}

########################################################################################################################
# Outputs

output "esxi-vcenter" {
  value = coalesce(var.pin_esxi_vcenter, data.aws_ami.vcenter.id)
}

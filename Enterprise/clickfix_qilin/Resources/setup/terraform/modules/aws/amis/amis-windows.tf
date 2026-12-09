#-----------------------------------------------------------------------------------------------------------------------
# Windows Desktop
#-----------------------------------------------------------------------------------------------------------------------
data "aws_ami" "windows-desktop-11" {
  most_recent = true
  owners      = [local.owners.windows-desktop-11]
  filter {
    name   = "tag:Name"
    values = [local.name_query.windows-desktop-11]
  }
}

#-----------------------------------------------------------------------------------------------------------------------
# Windows Server
#-----------------------------------------------------------------------------------------------------------------------
data "aws_ami" "windows-server-2022" {
  most_recent = true
  owners      = [local.owners.windows-server-2022]
  filter {
    name   = "name"
    values = [local.name_query.windows-server-2022]
  }
}

data "aws_ami" "windows-server-2025" {
  most_recent = true
  owners      = [local.owners.windows-server-2025]
  filter {
    name   = "name"
    values = [local.name_query.windows-server-2025]
  }
}


########################################################################################################################
# Outputs
output "windows-desktop-11" {
  value = coalesce(var.pin_windows_desktop_11, data.aws_ami.windows-desktop-11.id)
}
output "windows-server-2022" {
  value = coalesce(var.pin_windows_server_2022, data.aws_ami.windows-server-2022.id)
}
output "windows-server-2025" {
  value = coalesce(var.pin_windows_server_2025, data.aws_ami.windows-server-2025.id)
}

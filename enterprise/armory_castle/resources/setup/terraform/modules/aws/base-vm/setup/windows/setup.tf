# # TODO: unused
# # variable "hostname" {
# #   type        = string
# #   description = "Hostname to use for system"
# # }
# #
# # variable "active_directory_domain_name" {
# #   type        = string
# #   description = "Domain name for active directory, e.g. reddev.local"
# # }
# #
# # variable "admin_username" {
# #   type        = string
# #   description = "Admin username for VM"
# # }
# #
# # variable "admin_password" {
# #   type        = string
# #   description = "Admin password for VM"
# # }
#
# locals {
#   # truncate computer name to 15 chars per MS requirements
#   virtual_machine_fqdn = join(".", [var.hostname, var.active_directory_domain_name])
#   auto_logon_data      = "<AutoLogon><Password><Value>${var.admin_password}</Value></Password><Enabled>true</Enabled><LogonCount>1</LogonCount><Username>${var.admin_username}</Username></AutoLogon>"
#   first_logon_data     = file("./FirstLogonCommands.xml")
#   #  first_logon_data     = file("${path.module}/files/FirstLogonCommands.xml")
#   user_data_params = "Param($RemoteHostName = \"${local.virtual_machine_fqdn}\", $AdminUser = \"${var.admin_username}\", $AdminPass = \"${var.admin_password}\", $ComputerName = \"${var.hostname}\")"
#   user_data        = base64encode(join(" ", [local.user_data_params, file("./winrm.ps1")]))
# }

variable "ami_owners" {
  description = "List of AMI owners to filter by"
  type        = list(string)
  default     = ["self"]
}

variable "pin_windows_desktop_11" {
  description = "Pin to the desired ami_id (e.g., ami-01a15dfc48279bf55)"
  default     = null
}
variable "pin_windows_server_2022" {
  description = "Pin to the desired ami_id (e.g., ami-01a15dfc48279bf55)"
  default     = null
}
variable "pin_windows_server_2025" {
  description = "Pin to the desired ami_id (e.g., ami-01a15dfc48279bf55)"
  default     = null
}
variable "pin_linux_kali" {
  description = "Pin to the desired ami_id (e.g., ami-01a15dfc48279bf55)"
  default     = null
}
variable "pin_linux_ubuntu_noble" {
  description = "Pin to the desired ami_id (e.g., ami-01a15dfc48279bf55)"
  default     = null
}
variable "pin_esxi_vcenter" {
  description = "Pin to the desired ami_id (e.g., ami-01a15dfc48279bf55)"
  default     = null
}
variable "pin_freebsd_opnsense" {
  description = "Pin to the desired ami_id (e.g., ami-01a15dfc48279bf55)"
  default     = null
}
variable "pin_macos_arm_sonoma" {
  description = "Pin to the desired ami_id (e.g., ami-01a15dfc48279bf55)"
  default     = null
}
variable "pin_macos_arm_ventura" {
  description = "Pin to the desired ami_id (e.g., ami-01a15dfc48279bf55)"
  default     = null
}
variable "pin_macos_intel_ventura" {
  description = "Pin to the desired ami_id (e.g., ami-01a15dfc48279bf55)"
  default     = null
}
variable "pin_macos_arm_bigsur" {
  description = "Pin to the desired ami_id (e.g., ami-01a15dfc48279bf55)"
  default     = null
}
variable "pin_macos_arm_monterrey" {
  description = "Pin to the desired ami_id (e.g., ami-01a15dfc48279bf55)"
  default     = null
}

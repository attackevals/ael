############################################################################
### Internal
############################################################################
variable "name" {
  type        = string
  description = "[REQUIRED] Base name of resource"
}

variable "description" {
  type        = string
  description = "[REQUIRED] Description tag of resource group"
}

variable "tags" {
  type        = map(string)
  description = "[REQUIRED] Tags to attach to resources"
}

#############################################################################
#### Networking
#############################################################################

variable "target_nic_id" {
  type        = any
  description = "[REQUIRED] The ID of target network interface to mirror traffic to send mirrored traffic"
}

variable "interface_ids" {
  type        = list(any)
  description = "[REQUIRED] Source network interfaces (List of IDs) to create mirror sessions. Target will be target_nic_id. (max 10)"
  validation {
    condition     = length(var.interface_ids) <= 10
    error_message = "The number of instance IDs cannot exceed 10."
  }
}

variable "availability_zone" {
  type        = string
  description = "[REQUIRED] Availability zone to place AWS resource"
  default     = "us-east-1a"
}

# Terraform variables
variable "name-prefix" {
  type        = string
  description = "String prefix for resource names"
}

variable "aws-shared-credentials" {
  type        = list(string)
  description = "AWS credentials to use with Terraform"
}

variable "aws-region" {
  type        = string
  description = "AWS region to use, (default: us-east-1)"
  default     = "us-east-1"
}

variable "cloud-account-management-id" {
  type        = string
  description = "12-digit account ID for the cloud environment"
}

variable "cloud-account-detections-id" {
  type        = string
  description = "12-digit account id for Detections cloud environment on AWS"
}

variable "cloud-account-protections-id" {
  type        = string
  description = "12-digit account id for Protections cloud environment on AWS"
}

variable "vendor" {
  type        = string
  description = "Name of vendor to associate to range"
}

variable "tags" {
  type        = map(string)
  description = "A map of tags to add to all resources"
  default     = {}
}

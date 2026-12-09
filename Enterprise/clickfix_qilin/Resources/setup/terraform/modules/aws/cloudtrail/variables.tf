variable "name_prefix" { type = string }

variable "home_region" {
  type        = string
  description = "Region the trail is created in. Must match the provider's region."
}

variable "log_retention_days" {
  type    = number
  default = 90
}

variable "force_destroy" {
  type    = bool
  default = false
}

variable "enable_sqs" {
  type        = bool
  default     = true
  description = "Create an SQS queue subscribed to the SNS topic, for Splunk's SQS-based S3 input."
}

variable "s3_data_event_bucket_arns" {
  type        = list(string)
  default     = []
  description = "Bucket ARNs to log object-level events for. Do NOT include the trail's own log bucket."
}

variable "s3_data_events_all_buckets" {
  type        = bool
  default     = false
  description = "Log object-level events for every bucket except the trail's own. Expensive."
}

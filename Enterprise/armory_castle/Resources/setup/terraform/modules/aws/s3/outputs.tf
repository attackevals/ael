output "detections_cloud_bucket_name" {
  value       = aws_s3_bucket.detections_cloud.bucket
  description = "Name of the S3 bucket used by the cloud detections account"
}

output "protections_cloud_bucket_name" {
  value       = aws_s3_bucket.protections_cloud.bucket
  description = "Name of the S3 bucket used by the cloud protections account"
}

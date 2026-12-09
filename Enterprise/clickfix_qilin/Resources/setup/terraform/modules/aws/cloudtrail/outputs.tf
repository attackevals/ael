output "trail_arn" { value = aws_cloudtrail.this.arn }
output "bucket_name" { value = aws_s3_bucket.trail.id }
output "bucket_arn" { value = aws_s3_bucket.trail.arn }
output "sns_topic_arn" { value = aws_sns_topic.trail.arn }
output "sqs_queue_url" { value = try(aws_sqs_queue.trail[0].id, null) }
output "sqs_queue_arn" { value = try(aws_sqs_queue.trail[0].arn, null) }

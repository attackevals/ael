# ## Cloudtrail, bucket, and SNS topic
# ## Uncomment following to enable
#
# data "aws_caller_identity" "detection" {
#   provider = aws.cloud-detections
# }
#
# data "aws_partition" "detection" {
#   provider = aws.cloud-detections
# }
#
# data "aws_region" "detection" {
#   provider = aws.cloud-detections
# }
#
# # -----------------------------------------------------------------------------
# resource "aws_s3_bucket" "detections-cloudtrail-events" {
#   provider = aws.cloud-detections
#   bucket   = "aws-cloudtrail-detections-${var.name-prefix}"
#
#   tags = merge(var.tags, { Name = "Cloudtrail Events" })
#
#   lifecycle {
#      prevent_destroy = true
#   }
#   force_destroy = true
# }
#
# resource "aws_sns_topic" "detections_cloudtrail_events" {
#   provider = aws.cloud-detections
#
#   name = "cloudtrail-detections-${var.name-prefix}"
#   tags = var.tags
# }
#
# resource "aws_cloudtrail" "vendor-cloudtrail-detections" {
#   provider       = aws.cloud-detections
#   name           = "${var.name-prefix}-cloudtrail"
#   s3_bucket_name = aws_s3_bucket.detections-cloudtrail-events.id
#   #   s3_key_prefix                 = "prefix"
#   include_global_service_events = false
#   is_multi_region_trail         = false
#   #   region                        = "us-east-1"
#   sns_topic_name = aws_sns_topic.detections_cloudtrail_events.arn
#
#   event_selector {
#     read_write_type           = "All"
#     include_management_events = true
#
#     data_resource {
#       type   = "AWS::S3::Object"
#       values = ["arn:aws:s3:::${aws_s3_bucket.detections_cloud.bucket}/"]
#     }
#   }
#   tags = var.tags
#
#   depends_on = [
#     aws_s3_bucket_policy.detections-cloudtrail-bucket-policy,
#     aws_sns_topic_policy.detection-attach-sns-policy
#   ]
# }
#
# data "aws_iam_policy_document" "s3_cloudtrail" {
#   provider = aws.cloud-detections
#   statement {
#     sid    = "AWSCloudTrailAclCheck"
#     effect = "Allow"
#
#     principals {
#       type        = "Service"
#       identifiers = ["cloudtrail.amazonaws.com"]
#     }
#
#
#     actions   = ["s3:GetBucketAcl"]
#     resources = [aws_s3_bucket.detections-cloudtrail-events.arn]
#     condition {
#       test     = "StringEquals"
#       variable = "aws:SourceArn"
#       values   = ["arn:${data.aws_partition.detection.partition}:cloudtrail:${data.aws_region.detection.id}:${data.aws_caller_identity.detection.account_id}:trail/${var.name-prefix}-cloudtrail"]
#     }
#   }
#   statement {
#     sid    = "AWSCloudTrailWrite"
#     effect = "Allow"
#
#     principals {
#       type        = "Service"
#       identifiers = ["cloudtrail.amazonaws.com"]
#     }
#
#     actions   = ["s3:PutObject"]
#     resources = ["${aws_s3_bucket.detections-cloudtrail-events.arn}/AWSLogs/${data.aws_caller_identity.detection.account_id}/*"]
#
#     condition {
#       test     = "StringEquals"
#       variable = "s3:x-amz-acl"
#       values   = ["bucket-owner-full-control"]
#     }
#
#     condition {
#       test     = "StringEquals"
#       variable = "aws:SourceArn"
#       values   = ["arn:${data.aws_partition.detection.partition}:cloudtrail:${data.aws_region.detection.id}:${data.aws_caller_identity.detection.account_id}:trail/${var.name-prefix}-cloudtrail"]
#     }
#   }
# }
#
# resource "aws_s3_bucket_policy" "detections-cloudtrail-bucket-policy" {
#   provider = aws.cloud-detections
#   bucket   = aws_s3_bucket.detections-cloudtrail-events.id
#   policy   = data.aws_iam_policy_document.s3_cloudtrail.json
# }
#
# resource "aws_sns_topic_policy" "detection-attach-sns-policy" {
#   provider = aws.cloud-detections
#   arn      = aws_sns_topic.detections_cloudtrail_events.arn
#   policy   = data.aws_iam_policy_document.detection_sns_cloudtrail_policy.json
# }
#
# data "aws_iam_policy_document" "detection_sns_cloudtrail_policy" {
#   policy_id = "__default_policy_ID"
#
#   statement {
#     actions = [
#       "SNS:Subscribe",
#       "SNS:SetTopicAttributes",
#       "SNS:RemovePermission",
#       "SNS:Receive",
#       "SNS:Publish",
#       "SNS:ListSubscriptionsByTopic",
#       "SNS:GetTopicAttributes",
#       "SNS:DeleteTopic",
#       "SNS:AddPermission",
#     ]
#
#     effect = "Allow"
#     condition {
#       test     = "StringEquals"
#       variable = "AWS:SourceOwner"
#
#       values = [
#         data.aws_caller_identity.detection.account_id,
#       ]
#     }
#
#     principals {
#       type        = "AWS"
#       identifiers = ["*"]
#     }
#
#     resources = [
#       aws_sns_topic.detections_cloudtrail_events.arn,
#     ]
#
#     sid = "__default_statement_ID"
#   }
#   statement {
#     sid    = "AWSCloudTrailSNSPolict"
#     effect = "Allow"
#
#     principals {
#       type        = "Service"
#       identifiers = ["cloudtrail.amazonaws.com"]
#     }
#     actions = [
#       "SNS:Publish",
#     ]
#     resources = [aws_sns_topic.detections_cloudtrail_events.arn]
#
#     condition {
#       test     = "StringEquals"
#       variable = "AWS:SourceArn"
#
#       values = [
#         "arn:${data.aws_partition.detection.partition}:cloudtrail:${data.aws_region.detection.id}:${data.aws_caller_identity.detection.account_id}:trail/${var.name-prefix}-cloudtrail",
#       ]
#     }
#   }
# }

# ## Cloudtrail, bucket, and SNS topic
# ## Uncomment following to enable
#
# data "aws_caller_identity" "protections" {
#   provider = aws.cloud-protections
# }
#
# data "aws_partition" "protections" {
#   provider = aws.cloud-protections
# }
#
# data "aws_region" "protections" {
#   provider = aws.cloud-protections
# }
#
# # -----------------------------------------------------------------------------
# resource "aws_s3_bucket" "protections-cloudtrail-events" {
#   provider = aws.cloud-protections
#   bucket   = "aws-cloudtrail-protections-${var.name-prefix}"
#
#   tags = merge(var.tags, { Name = "Cloudtrail Events" })
#
#   lifecycle {
#   #   prevent_destroy =  true
#   }
#   force_destroy = true
#
# }
#
# resource "aws_sns_topic" "protections_cloudtrail_events" {
#   provider = aws.cloud-protections
#
#   name = "cloudtrail-protections-${var.name-prefix}"
#   tags = var.tags
# }
#
# resource "aws_cloudtrail" "vendor-cloudtrail-protections" {
#   provider                      = aws.cloud-protections
#   name                          = "${var.name-prefix}-cloudtrail"
#   s3_bucket_name                = aws_s3_bucket.protections-cloudtrail-events.id
#   include_global_service_events = false
#   is_multi_region_trail         = false
#   sns_topic_name                = aws_sns_topic.protections_cloudtrail_events.arn
#
#   event_selector {
#     read_write_type           = "All"
#     include_management_events = true
#
#     data_resource {
#       type   = "AWS::S3::Object"
#       values = ["arn:aws:s3:::${aws_s3_bucket.protections_cloud.bucket}/"]
#     }
#   }
#   tags = var.tags
#
#   depends_on = [
#     aws_s3_bucket_policy.protections-cloudtrail-bucket-policy,
#     aws_sns_topic_policy.protections-attach-sns-policy
#   ]
# }
#
# data "aws_iam_policy_document" "s3_cloudtrail_protections" {
#   provider = aws.cloud-protections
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
#     resources = [aws_s3_bucket.protections-cloudtrail-events.arn]
#     condition {
#       test     = "StringEquals"
#       variable = "aws:SourceArn"
#       values   = ["arn:${data.aws_partition.protections.partition}:cloudtrail:${data.aws_region.protections.id}:${data.aws_caller_identity.protections.account_id}:trail/${var.name-prefix}-cloudtrail"]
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
#     resources = ["${aws_s3_bucket.protections-cloudtrail-events.arn}/AWSLogs/${data.aws_caller_identity.protections.account_id}/*"]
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
#       values   = ["arn:${data.aws_partition.protections.partition}:cloudtrail:${data.aws_region.protections.id}:${data.aws_caller_identity.protections.account_id}:trail/${var.name-prefix}-cloudtrail"]
#     }
#   }
# }
#
# resource "aws_s3_bucket_policy" "protections-cloudtrail-bucket-policy" {
#   provider = aws.cloud-protections
#   bucket   = aws_s3_bucket.protections-cloudtrail-events.id
#   policy   = data.aws_iam_policy_document.s3_cloudtrail_protections.json
# }
#
# resource "aws_sns_topic_policy" "protections-attach-sns-policy" {
#   provider = aws.cloud-protections
#   arn      = aws_sns_topic.protections_cloudtrail_events.arn
#   policy   = data.aws_iam_policy_document.protections_sns_cloudtrail_policy.json
# }
#
# data "aws_iam_policy_document" "protections_sns_cloudtrail_policy" {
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
#         data.aws_caller_identity.protections.account_id,
#       ]
#     }
#
#     principals {
#       type        = "AWS"
#       identifiers = ["*"]
#     }
#
#     resources = [
#       aws_sns_topic.protections_cloudtrail_events.arn,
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
#     resources = [aws_sns_topic.protections_cloudtrail_events.arn]
#
#     condition {
#       test     = "StringEquals"
#       variable = "AWS:SourceArn"
#
#       values = [
#         "arn:${data.aws_partition.protections.partition}:cloudtrail:${data.aws_region.protections.id}:${data.aws_caller_identity.protections.account_id}:trail/${var.name-prefix}-cloudtrail",
#       ]
#     }
#   }
# }

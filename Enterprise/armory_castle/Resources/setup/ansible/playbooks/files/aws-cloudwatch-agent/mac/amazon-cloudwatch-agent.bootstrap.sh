#!/bin/sh

set -ex

# check if they are defined using instance tags
if [ "${ENV_NAME}" = "" ]; then
	REGION=$(curl -s http://169.254.169.254/latest/meta-data/placement/availability-zone | sed 's/.$//')
	INSTANCE_ID=$(curl -s http://169.254.169.254/latest/meta-data/instance-id)
	TAGS=$(/opt/homebrew/bin/aws ec2 describe-tags --region $REGION --filters "Name=resource-id,Values=$INSTANCE_ID" | jq -r '.Tags[]')

	VENDOR_NAME=$(echo "$TAGS" | jq -r 'select(.Key == "Vendor") | .Value')
	HOSTNAME_NAME=$(echo "$TAGS" | jq -r 'select(.Key == "Hostname") | .Value')
	INSTANCE_NAME=$(echo "$TAGS" | jq -r 'select(.Key == "Name") | .Value')
fi

# make it easier to figure out what went wrong with some defaults
VENDOR_NAME=${VENDOR_NAME:-'Vendor-default'}
HOSTNAME_NAME=${HOSTNAME_NAME:-'Hostname-Name'}
INSTANCE_NAME=${INSTANCE_NAME:-'Instance-Name-default'}

# the agent manipulates the contents of amazon-cloudwatch-agent.d on startup to generate the toml file it actually uses
# copy the original unmanipulated agent config files from the special 'env.d' dir into the expected dir
cp /opt/aws/amazon-cloudwatch-agent/etc/amazon-cloudwatch-agent.env.d/*.json /opt/aws/amazon-cloudwatch-agent/etc/amazon-cloudwatch-agent.d

# substitute the placeholders
find /opt/aws/amazon-cloudwatch-agent/etc/amazon-cloudwatch-agent.d -type f -name "*.json" -exec \
	sed -i '' 's/VENDOR_NAME/'"${VENDOR_NAME}"'/g;s/HOSTNAME_NAME/'"${HOSTNAME_NAME}"'/g;s/INSTANCE_NAME/'"${INSTANCE_NAME}"'/g' {} +

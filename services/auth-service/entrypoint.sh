#!/bin/sh
CONFIG_FILE="/etc/auth-service/config.yaml"

exec auth-service -c "$CONFIG_FILE"

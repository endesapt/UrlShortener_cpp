#!/bin/sh
CONFIG_FILE="/etc/link-service/config.yaml"

if [ -n "$DB_CONNECTION" ]; then
    sed -i "s|dbconnection:.*|dbconnection: '$DB_CONNECTION'|" "$CONFIG_FILE"
fi

exec link-service -c "$CONFIG_FILE"

#!/bin/sh
CONFIG_FILE="/etc/redirect-service/config.yaml"

if [ -n "$DB_CONNECTION" ]; then
    sed -i "s|dbconnection:.*|dbconnection: '$DB_CONNECTION'|" "$CONFIG_FILE"
fi

exec redirect-service -c "$CONFIG_FILE"

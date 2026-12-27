#!/usr/bin/env bash

# Usage: ./scan.sh

for i in {0..255}; do
  IP="10.10.1.${i}"
  proxychains4 curl -I "http://$IP"
done


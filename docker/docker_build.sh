#!/bin/bash
set -e

IMAGE_NAME="j00ny0un9/team_03_project:0.1.0"

docker build \
  --build-arg UID="$(id -u)" \
  --build-arg GID="$(id -g)" \
  -t "$IMAGE_NAME" \
  -f docker/Dockerfile .

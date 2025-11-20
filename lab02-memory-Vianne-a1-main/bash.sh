#!/usr/bin/bash

# Set the clone URL
cloneurl="https://github.com/Stuycs-K/lab02-memory-Vianne-a1"

# Clone the repository
git clone $cloneurl

# Extract the directory name from the URL (after the last '/')
repo_name=$(basename "$cloneurl" .git)

# Navigate to the cloned directory
cd "$repo_name" || exit 1

# Compile the project
make compile

# Run the project
make run

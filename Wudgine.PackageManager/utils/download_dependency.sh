#!/bin/bash

# Выходим немедленно, если команда завершилась с ненулевым статусом.
set -e

InstallDep() {
  not_replacable_source "${PROJECT_ROOT}/deps/$1/$1.sh"
}


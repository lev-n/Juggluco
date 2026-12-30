#!/bin/sh
# ./run.sh [number of changes]     CXX=clang++-20 ./run.sh
cd "$(dirname "$0")" || exit 1
CPP=../..
[ "$(uname)" = Darwin ] && MAC="-D__in6_u=__u6_addr -Imac"
${CXX:-clang++} -std=gnu++26 -g -w -pthread -DWEAROS=1 -DWEAROS_MESSAGES=1 -DJUGGLUCO_APP=1 -DHAVE_NOPRCTL $MAC \
  -I. -I$CPP -I$CPP/share -I$CPP/settings -I$CPP/net -I$CPP/nums -I$CPP/LibAscon/inc mirrorend.cpp -o mirrorend && ./mirrorend "${1:-20}"

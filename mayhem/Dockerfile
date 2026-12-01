# syntax=docker/dockerfile:1.7
#
# OpenEnroth commit image — builds on the org C/C++ base. Build from the repo root (with submodules
# checked out; mayhem.yml's actions/checkout uses `submodules: recursive`):
#   DOCKER_BUILDKIT=1 docker build -f mayhem/Dockerfile --build-arg COMMIT=$(git rev-parse HEAD) -t oe .
FROM ghcr.io/savantenvs/base:20261023

ARG COMMIT
ARG REPO_URL
ARG SOURCE_DATE_EPOCH
ARG SANITIZER_FLAGS
ARG COVERAGE_FLAGS=
ARG MAYHEM_JOBS=

# Upstream's CMakeModules/Dependencies.cmake requires ZLIB, FFmpeg, SDL3, OpenAL, PNG and OpenGL at configure
# time; cpptrace is pointed at apt's libdwarf instead of its configure-time FetchContent clone.
USER root
RUN [ -n "$SOURCE_DATE_EPOCH" ] && repro-sources-list.sh || true ; \
    apt-get update && apt-get install -yq --no-install-recommends \
        libsdl3-dev libavcodec-dev libavformat-dev libavutil-dev libswscale-dev libswresample-dev \
        libopenal-dev libpng-dev zlib1g-dev libgl-dev libdwarf-dev libzstd-dev \
 && rm -rf /var/lib/apt/lists/*

# thirdparty/ztd_text FetchContent-clones six soasis repos from `main` at configure time. Pin each to a commit
# and pre-fetch it here; build.sh points FETCHCONTENT_SOURCE_DIR_ZTD.<NAME> at these and disconnects.
RUN set -eux; d=/opt/toolchains/deps/ztd; mkdir -p "$d"; \
    for spec in cmake=382e34f32a4192dd8a3a15e326b155b32d1f60c4 \
                idk=a8f2f9dfe6afc68e28d7bc40254259743b48bb45 \
                inline_containers=80c5acbe8256c1802b3b0c006cbc0e0f61fea534 \
                encoding_tables=c0c5de5a45dee2fc3a8a3c6831d7070acae435ad \
                cuneicode=8ed6b88ee41a0edc398db8dbc53d61a6bf6a8f8f \
                platform=d03b15049adb00ffb67c0f46b888f2a611ecf21f; do \
      name="${spec%%=*}"; rev="${spec#*=}"; \
      git init -q "$d/$name"; \
      git -C "$d/$name" fetch -q --depth 1 "https://github.com/soasis/$name" "$rev"; \
      git -C "$d/$name" checkout -q FETCH_HEAD; \
      test "$(git -C "$d/$name" rev-parse HEAD)" = "$rev"; \
      rm -rf "$d/$name/.git"; \
    done; \
    chmod -R a+rX,go-w "$d"

USER mayhem
WORKDIR /mayhem
COPY --chown=2000:2000 . /mayhem

RUN if [ -x /opt/mayhem/ccache/prefill ]; then /opt/mayhem/ccache/prefill bash mayhem/build.sh; \
    else bash mayhem/build.sh; fi

RUN if [ -f mayhem/test.sh ]; then bash mayhem/test.sh; else echo "no mayhem/test.sh"; fi

LABEL org.opencontainers.image.source="${REPO_URL}" \
      org.opencontainers.image.revision="${COMMIT}" \
      rlenv.tier="commit" \
      rlenv.source_date_epoch="${SOURCE_DATE_EPOCH}" \
      rlenv.user="mayhem"

USER mayhem
WORKDIR /mayhem

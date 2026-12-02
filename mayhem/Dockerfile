# syntax=docker/dockerfile:1.7
# Commit image for motis: base + motis' pkg dependency closure (cached under /opt/toolchains/deps)
# + mayhem/build.sh (sanitized motis parser sources + libFuzzer harnesses + their gtest files).
FROM ghcr.io/savantenvs/base:20261023

ARG COMMIT
ARG REPO_URL
ARG SOURCE_DATE_EPOCH
ARG SANITIZER_FLAGS
ARG COVERAGE_FLAGS=
ARG MAYHEM_JOBS=

# motis fetches ~60 dependencies with its own `pkg` tool (cmake/pkg.cmake runs `pkg -l` at configure
# time). Fetch them ONCE here, at the commits pinned by .pkg/.pkg.lock, with a pinned pkg release, into
# /opt/toolchains/deps/motis-pkg-deps/src. build.sh copies them to ./deps (gitignored upstream) and a
# no-op /opt/pkg/pkg (found first by pkg.cmake's find_program HINTS) keeps configure offline.
USER root
ARG PKG_VER=v0.24
ARG PKG_SHA256=fca337a2bf71ca24a32f300da00a25ee9dcfad2a9af3decc2b0bb2fc717cba1f
COPY --chown=0:0 .pkg .pkg.lock /tmp/pkgwork/
RUN d=/opt/toolchains/deps/motis-pkg-deps && mkdir -p "$d" /opt/pkg \
 && curl -fsSL -o /tmp/pkg-real https://github.com/motis-project/pkg/releases/download/${PKG_VER}/pkg \
 && echo "${PKG_SHA256}  /tmp/pkg-real" | sha256sum -c - && chmod +x /tmp/pkg-real \
 && cd /tmp/pkgwork && git init -q . && /tmp/pkg-real -l -h -f \
 && find deps -name .git -prune -exec rm -rf {} + \
 && mv deps "$d/src" && cd / && rm -rf /tmp/pkgwork /tmp/pkg-real \
 && chmod -R a+rX "$d" \
 && printf '#!/bin/sh\n# offline stand-in for motis pkg: dependencies are pre-fetched in /opt/toolchains/deps\nexit 0\n' > /opt/pkg/pkg \
 && chmod 755 /opt/pkg/pkg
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

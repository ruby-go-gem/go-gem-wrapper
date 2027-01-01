# Same as go.mod, because golangci-lint may not support newer Go
ARG GO_VERSION=1.26
ARG RUBY_VERSION=4.1
# Keep in sync with .golangci-lint-version
ARG GOLANGCI_LINT_VERSION=2.9

FROM golang:${GO_VERSION}-alpine AS golang

FROM golangci/golangci-lint:v${GOLANGCI_LINT_VERSION}-alpine AS golangci-lint

FROM ruby:${RUBY_VERSION}-alpine

# gdb and strace are for debug in container
RUN apk add --no-cache git alpine-sdk libffi-dev openssl-dev yaml-dev linux-headers gdb strace

COPY --from=golang /usr/local/go /usr/local/go
COPY --from=golangci-lint /usr/bin/golangci-lint /usr/local/bin/

ENV PATH=/go/bin:/usr/local/go/bin:$PATH \
    GOPATH=/go

WORKDIR /app

COPY Gemfile Gemfile.lock ./
COPY _gem/go_gem.gemspec _gem/
COPY _gem/lib/go_gem/version.rb _gem/lib/go_gem/

RUN bundle config --local path vendor/bundle/ && \
    bundle install --jobs 4

COPY . .

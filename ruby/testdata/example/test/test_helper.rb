# frozen_string_literal: true

$LOAD_PATH.unshift File.expand_path("../lib", __dir__)
require "example"

require "test-unit"
require "timeout"

Dir["#{__dir__}/support/**/*.rb"].each { |f| require f }

# frozen_string_literal: true

module RubyHToGo
  # Manage config.yml
  class Config
    PROTECTED_FUNCTION_HEADER = File.expand_path("../../../../ruby/protected_function.h", __dir__)

    def initialize
      @config = YAML.load_file(File.expand_path("../../config.yml", __dir__))
    end

    # @return [String]
    def default_tag
      @config["default_tag"]
    end

    # @return [Array<String>]
    def available_tags
      @config["available_tags"]
    end

    # C functions which must be called via `rb_protect`
    # @return [Set<String>]
    def protected_functions
      @protected_functions ||=
        File.read(PROTECTED_FUNCTION_HEADER).scan(/^PROTECT(?:_VOID_\d+\(|_\d+\([^,]+, )(\w+)/).flatten.to_set
    end
  end
end

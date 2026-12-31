# frozen_string_literal: true

module RubyHToGo
  # Generate casts for arguments which may be functions implemented in Go
  module GoFunctionPointer
    # Functions which receive a pointer of a method implemented in C
    METHOD_DEFINITION_FUNCTIONS = %w[
      rb_define_global_function
      rb_define_method
      rb_define_method_id
      rb_define_module_function
      rb_define_private_method
      rb_define_protected_method
      rb_define_singleton_method
    ].freeze

    # Functions which receive callbacks. Values are numbers of arguments of each callback except the 1st one
    CALLBACK_FUNCTIONS = {
      "rb_ensure"            => [0, 0],
      "rb_mutex_synchronize" => [0],
      "rb_protect"           => [0],
      "rb_rescue"            => [0, 1],
    }.freeze

    # Functions which receive callbacks returning int. Values are pseudo arities defined in ruby/method.go
    FOREACH_FUNCTIONS = {
      "rb_hash_foreach" => "arityHashForeach",
      "rb_set_foreach"  => "aritySetForeach",
    }.freeze

    # @param function_name [String] name of the C function which receives the argument
    # @param args [Array<RubyHToGo::ArgumentDefinition>] all arguments of the C function
    # @param arg [RubyHToGo::ArgumentDefinition]
    # @return [String, nil] nil if the argument doesn't need a special cast
    def self.cast(function_name:, args:, arg:)
      case arg.type
      when "rb_alloc_func_t"
        "C.rb_alloc_func_t(toCMethodPointer(#{arg.go_name}, 0))"
      when "rb_block_call_func_t"
        "toCBlockPointer(#{arg.go_name})" unless arg.pointer
      else
        cast_function_pointer(function_name:, args:, arg:) if arg.pointer == :function
      end
    end

    # @param function_name [String]
    # @param args [Array<RubyHToGo::ArgumentDefinition>]
    # @param arg [RubyHToGo::ArgumentDefinition]
    # @return [String, nil]
    def self.cast_function_pointer(function_name:, args:, arg:)
      if METHOD_DEFINITION_FUNCTIONS.include?(function_name)
        "toCMethodPointer(#{arg.go_name}, #{args.last.go_name})"
      elsif CALLBACK_FUNCTIONS.key?(function_name)
        index = args.select { |a| a.pointer == :function }.index(arg)
        "toCCallbackPointer(#{arg.go_name}, #{CALLBACK_FUNCTIONS[function_name][index]})"
      elsif FOREACH_FUNCTIONS.key?(function_name)
        "registerGoFunction(#{arg.go_name}, #{FOREACH_FUNCTIONS[function_name]})"
      end
    end
    private_class_method :cast_function_pointer
  end
end

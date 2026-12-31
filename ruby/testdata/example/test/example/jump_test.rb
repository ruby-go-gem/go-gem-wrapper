# frozen_string_literal: true

module Example
  class JumpTest < Test::Unit::TestCase
    # Without unwinding Go frames, this many jumps leak about 100MB
    JUMP_COUNT = 50_000
    MAX_STACK_GROWTH = 10 * 1024 * 1024

    def assert_no_stack_leak(&)
      before = Example::Jump.go_stack_size
      JUMP_COUNT.times(&)
      growth = Example::Jump.go_stack_size - before

      assert { growth < MAX_STACK_GROWTH }
    end

    def assert_deferred
      before = Example::Jump.deferred_count
      yield
      assert { Example::Jump.deferred_count == before + 1 }
    end

    test "exception in block doesn't leak Go stack" do
      assert_no_stack_leak do
        Example::Jump.yield_with_defer { raise "error" }
      rescue RuntimeError
        # nop
      end
    end

    test "RbRaise doesn't leak Go stack" do
      assert_no_stack_leak do
        Example::Jump.raise_error("error")
      rescue ArgumentError
        # nop
      end
    end

    test "break doesn't leak Go stack" do
      assert_no_stack_leak { Example::Jump.yield_with_defer { break } }
    end

    test "defer is executed when block raises" do
      assert_deferred do
        error = assert_raise(RuntimeError) { Example::Jump.yield_with_defer { raise "error in block" } }
        assert { error.message == "error in block" }
      end
    end

    test "defer is executed when block breaks" do
      assert_deferred do
        assert { Example::Jump.yield_with_defer { break :broken } == :broken }
      end
    end

    test "defer is executed when block throws" do
      assert_deferred do
        assert { catch(:tag) { Example::Jump.yield_with_defer { throw :tag, :thrown } } == :thrown }
      end
    end

    test "exception is carried through nested Go methods" do
      before = Example::Jump.deferred_count

      result = Example::Jump.yield_with_defer do
        Example::Jump.yield_with_defer { Example::Jump.raise_error("nested") }
      rescue ArgumentError => e
        e.message
      end

      assert { result == "nested" }
      assert { Example::Jump.deferred_count == before + 2 }
    end

    test "RbRaise keeps backtrace" do
      error = assert_raise(ArgumentError) { Example::Jump.raise_error("error") }

      assert { error.message == "error" }
      assert { error.backtrace.first.start_with?(__FILE__) }
    end

    test "conversion error is raised" do
      assert_raise(TypeError) { Example.sum("1", 2) }
    end

    test "RbProtect catches exception raised in callback implemented in Go" do
      error = assert_raise(ArgumentError) { Example::Jump.protect("in callback") }
      assert { error.message == "in callback" }
    end

    test "RbRescue rescues exception raised in callback implemented in Go" do
      error = Example::Jump.rescue_error("in callback")

      assert { error.is_a?(ArgumentError) }
      assert { error.message == "in callback" }
    end

    test "RbBlockCall with callback implemented in Go" do
      yielded = []
      result = Example::Jump.call_each([1, 2, 3], nil) { |i| yielded << i }

      assert { yielded == [1, 2, 3] }
      assert { result == [1, 2, 3] }
    end

    test "RbIterBreakValue breaks RbBlockCall" do
      yielded = []
      result = Example::Jump.call_each([1, 2, 3], 2) { |i| yielded << i }

      assert { yielded == [1] }
      assert { result == 2 }
    end

    test "exception in callback of RbBlockCall doesn't leak Go stack" do
      assert_no_stack_leak do
        Example::Jump.call_each([1], nil) { raise "error" }
      rescue RuntimeError
        # nop
      end
    end

    test "RbHashForeach with callback implemented in Go" do
      yielded = []
      Example::Jump.hash_foreach({ a: 1, b: 2 }) { |i| yielded << i }

      assert { yielded == [1, 2] }
    end

    test "exception in callback of RbHashForeach doesn't leak Go stack" do
      assert_no_stack_leak do
        Example::Jump.hash_foreach({ a: 1 }) { raise "error" }
      rescue RuntimeError
        # nop
      end
    end

    test "RbSetForeach with callback implemented in Go" do
      omit "rb_set_foreach is available since Ruby 4.0" if RUBY_VERSION < "4.0"

      yielded = []
      Example::Jump.set_foreach(Set[1, 2]) { |i| yielded << i }

      assert { yielded == [1, 2] }
    end

    test "exception in callback of RbSetForeach doesn't leak Go stack" do
      omit "rb_set_foreach is available since Ruby 4.0" if RUBY_VERSION < "4.0"

      assert_no_stack_leak do
        Example::Jump.set_foreach(Set[1]) { raise "error" }
      rescue RuntimeError
        # nop
      end
    end

    # Go frames are skipped in this case, but the exception must be raised
    test "exception raised by C function called directly" do
      100.times do
        error = assert_raise(ArgumentError) do
          Example::Jump.yield_with_defer { Example::Jump.raise_directly }
        end
        assert { error.message == "direct" }
      end

      assert { Example::Jump.yield_with_defer { :ok } == :ok }
    end

    test "exception in method written in C doesn't leak Go stack" do
      assert_no_stack_leak do
        Example::Jump.raise_in_c
      rescue ArgumentError
        # nop
      end
    end

    test "arguments and arity are kept" do
      assert { Example::Jump.args == [] }
      assert { Example::Jump.args(1, 2) == [1, 2] }
      assert { Example::Jump.args_array(1, 2) == [1, 2] }
      assert { Example::Jump.args3(1, 2, 3) == [1, 2, 3] }
      assert { Example::Jump.method(:args3).arity == 3 }
      assert_raise(ArgumentError) { Example::Jump.args3(1) }
    end
  end
end

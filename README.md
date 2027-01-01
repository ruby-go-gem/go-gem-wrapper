# go-gem-wrapper
`go-gem-wrapper` is a wrapper for creating Ruby native extension in [Go](https://go.dev/)

[![GitHub Tag](https://img.shields.io/github/v/tag/ruby-go-gem/go-gem-wrapper)](https://github.com/ruby-go-gem/go-gem-wrapper/releases)
[![build](https://github.com/ruby-go-gem/go-gem-wrapper/actions/workflows/build.yml/badge.svg)](https://github.com/ruby-go-gem/go-gem-wrapper/actions/workflows/build.yml)
[![Coverage Status](https://coveralls.io/repos/github/ruby-go-gem/go-gem-wrapper/badge.svg)](https://coveralls.io/github/ruby-go-gem/go-gem-wrapper)
[![Go Reference](https://pkg.go.dev/badge/github.com/ruby-go-gem/go-gem-wrapper.svg)](https://pkg.go.dev/github.com/ruby-go-gem/go-gem-wrapper)

## Overview
| Directory        | Name                                                  | API Reference                                            |
|------------------|-------------------------------------------------------|----------------------------------------------------------|
| [/](/)           | `github.com/ruby-go-gem/go-gem-wrapper` (Go module)   | https://pkg.go.dev/github.com/ruby-go-gem/go-gem-wrapper |
| [/_gem/](/_gem/) | [go_gem](https://rubygems.org/gems/go_gem) (Ruby gem) | https://ruby-go-gem.github.io/go-gem-wrapper/            |

## Requirements
* Go 1.26+
* Ruby 3.3+
* glibc or musl
  * musl (often used in alpine) needs `LD_PRELOAD`. See [Using on musl](#using-on-musl)

See [.github/workflows/matrix.json](.github/workflows/matrix.json) for details

## Getting started
Run followings

1. `bundle gem <GEM_NAME> --ext=go` **(Requires bundler v4.0.0.beta1+)**
2. `bundle install`
3. `bundle exec rake go:mod_tidy`

## Implementing Ruby methods in Go
For example, consider the following Ruby method implemented in Go

```ruby
module Example
  def self.sum(a, b)
    a + b
  end
end
```

### 1. Implementing function in Go
```go
// ext/GEM_NAME/GEM_NAME.go

//export rb_example_sum
func rb_example_sum(_ C.VALUE, a C.VALUE, b C.VALUE) C.VALUE {
	aLong := ruby.NUM2LONG(ruby.VALUE(a))
	bLong := ruby.NUM2LONG(ruby.VALUE(b))

	sum := aLong + bLong

	return C.VALUE(ruby.LONG2NUM(sum))
}
```

### 2. Write C function definitions for Go functions
```go
// ext/GEM_NAME/GEM_NAME.go

/*
#include "example.h"

// TODO: Append this
VALUE rb_example_sum(VALUE self, VALUE a, VALUE b);
*/
import "C"
```

### 3. Call exported C functions with the Init function
```go
// ext/GEM_NAME/GEM_NAME.go

//export Init_example
func Init_example() {
	rb_mExample := ruby.RbDefineModule("Example")

	// TODO: Append this
	ruby.RbDefineSingletonMethod(rb_mExample, "sum", C.rb_example_sum, 2)
}
```

### More examples
See also

* [ruby/testdata/example/ext/example/example.go](ruby/testdata/example/ext/example/example.go)
* [ruby/testdata/example/ext/example/tests.go](ruby/testdata/example/ext/example/tests.go)

## Calling CRuby functions within goroutine
CRuby functions can be called only from threads created by Ruby. Calling them directly within goroutine causes SEGV.

Use `ruby.WithCallerThread` to run them on the Ruby thread which called the method.

```go
//export rb_example_yield_within_goroutine
func rb_example_yield_within_goroutine(_ C.VALUE, arg C.VALUE) C.VALUE {
	var blockResult ruby.VALUE

	// The function is run in a new goroutine, and WithCallerThread waits for it to return
	ruby.WithCallerThread(func(th *ruby.CallerThread) {
		var wg sync.WaitGroup

		wg.Go(func() {
			// NG: ruby.RbYield(ruby.VALUE(arg))
			result, err := th.Call(func() ruby.VALUE {
				return ruby.RbYield(ruby.VALUE(arg))
			})
			if err != nil {
				// The Ruby thread has already left (e.g. an exception was raised in the block)
				return
			}
			blockResult = result
		})

		wg.Wait()
	})

	return C.VALUE(blockResult)
}
```

* Functions passed to `Call` and `Do` are run one by one with GVL. Do heavy work outside of them to run it in parallel
* Results of `Call` are protected from Ruby's GC only until `WithCallerThread` returns. To build an object from multiple results (e.g. `ruby.Slice2rbAry`), do it within another `Call`
* Ruby objects referenced only from Go aren't protected from GC. When objects created before `WithCallerThread` are used in it, pass them as `ruby.WithCallerThread(func(th *ruby.CallerThread) { ... }, value1, value2)`
* Don't call `Call` and `Do` within a function passed to them, because it causes a deadlock

## Exceptions
When a Ruby exception, `break` or `throw` leaves a method implemented in Go, it is carried by Go's `panic` and resumed after all Go functions have returned. So `defer` is executed as usual.

* If you use `recover()`, panic again with values which aren't yours. Otherwise the Ruby exception is lost
* Go functions are skipped without executing `defer`, and a part of the Go stack leaks in the following cases. Don't raise exceptions repeatedly in them, because the process finally crashes with a stack overflow
  * A C function which isn't listed in [ruby/protected_function.h](ruby/protected_function.h), or is called directly like `C.rb_exc_raise`, raises an exception
  * An exception is raised in a function which isn't called as a method, a block, or a callback of `RbProtect`, `RbEnsure`, `RbRescue`, `RbMutexSynchronize`, `RbHashForeach` and `RbSetForeach` (e.g. the `Init` function and callbacks of `RbIvarForeach`)
* When you pass a function written in C to `RbDefineMethod` etc., wrap it like `ruby.RbDefineMethod(klass, "name", ruby.CFunction(C.rb_foo), 0)`. Otherwise exceptions raised in it leak a part of the Go stack, and it can't catch exceptions raised by Go functions

## Using on musl
Ruby on musl (e.g. `ruby:4.1-alpine`) fails to load gems written in Go with `initial-exec TLS resolves to dynamic definition` or a segmentation fault, because shared libraries built by Go can't be loaded after a process has started. This is a limitation of Go. (See https://github.com/golang/go/issues/54805)

To avoid this, pass the path of the built `.so` file to `LD_PRELOAD` when running Ruby.

```bash
LD_PRELOAD=/path/to/GEM_NAME/lib/GEM_NAME/GEM_NAME.so bundle exec ruby app.rb
```

* If you use multiple gems written in Go, pass all of them separated by `:`
* `LD_PRELOAD` is inherited by child processes, so the Go runtime also starts in them. Set it only for the Ruby process, not for the whole container (e.g. `ENV` in `Dockerfile`)

## Coverage
We provide auto-generated bindings for (almost) all CRuby functions available when including `ruby.h` :muscle:

See below for details.

* [ruby/enum_ruby_3_3_generated.go](ruby/enum_ruby_3_3_generated.go)
* [ruby/function_ruby_3_3_generated.go](ruby/function_ruby_3_3_generated.go)
* [ruby/type_ruby_3_3_generated.go](ruby/type_ruby_3_3_generated.go)
* [_tools/ruby_h_to_go/](_tools/ruby_h_to_go/)

## Specification
### Method name mapping from CRuby to Go
CRuby methods are mapped to Go methods based on the following rules

* No lowercase letters included (`/^[A-Z0-9_]+$/`)
  * No changes
  * e.g. `RB_NUM2UINT` (CRuby) -> `ruby.RB_NUM2UINT` (Go)
* Lowercase letters included
  * Converted to CamelCase
  * e.g. `rb_define_method` (CRuby) -> `ruby.RbDefineMethod` (Go)

### Limitation
Most of the methods defined in `ruby.h` are automatically generated and defined in [ruby/function_ruby_3_3_generated.go](ruby/function_ruby_3_3_generated.go).

However, some of the methods listed below are not supported.

#### 1. deprecated or internal methods
See `function.exclude_name` in https://github.com/ruby-go-gem/ruby_header_parser/blob/main/config/default.yml

#### 2. Methods with variable-length arguments
Because Go's variable-length arguments couldn't be passed directly to C.

However, it is possible to execute functions with variable length arguments in CRuby from Go with a hack like `RbRaise` in [ruby/ruby_internal_error.go](ruby/ruby_internal_error.go)

#### 3. Macro functions
https://github.com/ruby-go-gem/ruby_header_parser parses the preprocessed `ruby.h`. [^preprocessed]

[^preprocessed]: https://github.com/ruby-go-gem/ruby_header_parser/blob/v0.4.2/lib/ruby_header_parser/parser.rb#L166-L173

Since preprocessed header files don't contain macro functions, they are not automatically generated.

If you need a macro function, please implement it yourself and submit a patch.

See https://github.com/ruby-go-gem/go-gem-wrapper/pull/323

## Developing
### Build
Run `bundle exec rake build_all`.

See `bundle exec rake -T` for more tasks.

### Build in docker container
e.g.

```bash
docker build --file=_dockerfiles/alpine.dockerfile -t go-gem-wrapper .
# or
docker build --file=_dockerfiles/alpine.dockerfile -t go-gem-wrapper --build-arg GO_VERSION=1.27 --build-arg RUBY_VERSION=3.4 .

docker run --rm -it go-gem-wrapper sh
```

Run `bundle exec rake go:build_all go_gem:test` in container.

To test `ruby/testdata/example/` in container, run followings

```bash
cd ruby/testdata/example/
bundle exec rake compile
LD_PRELOAD=$PWD/lib/example/example.so bundle exec rake test
```

### See `godoc` in local
```bash
go install golang.org/x/tools/cmd/godoc@latest
godoc
```

open http://localhost:6060/pkg/github.com/ruby-go-gem/go-gem-wrapper/ruby/

### Call C functions which may raise exceptions
Add them to [ruby/protected_function.h](ruby/protected_function.h), and run `bundle exec rake ruby_h_to_go` with all supported ruby versions.

### Release
1. Run `bundle exec rake changelog`
2. Add release note to [CHANGELOG.md](CHANGELOG.md)
3. Update [_gem/lib/go_gem/version.rb](_gem/lib/go_gem/version.rb)
4. `bundle install && git add Gemfile.lock && git commit -m "Update Gemfile.lock"`
5. `git push`
6. Run https://github.com/ruby-go-gem/go-gem-wrapper/actions/workflows/release_manual.yml

### Support new ruby version
1. Run `go mod vendor`
2. Run `bundle install`
3. Add new version to [.github/workflows/matrix.json](.github/workflows/matrix.json)
4. Update `spec.required_ruby_version` in [_gem/go_gem.gemspec](_gem/go_gem.gemspec)
5. Add new version to [_tools/ruby_h_to_go/config.yml](_tools/ruby_h_to_go/config.yml)
6. Run `bundle exec rake ruby_h_to_go` in latest ruby version
7. Run `bundle exec rake ruby_h_to_go` in [`default_tag`](_tools/ruby_h_to_go/config.yml) ruby version
8. Create Pull Request
9. [Release new version](#release)
10. Update ruby version in [.tool-versions](.tool-versions)

## Original idea
[Ruby meets Go - RubyKaigi 2015](https://rubykaigi.org/2015/presentations/mmasaki/)

## Presentation
* [Road to Go gem](https://rubykaigi.org/2025/presentations/sue445.html) at [RubyKaigi 2025](https://rubykaigi.org/2025/) :gem:

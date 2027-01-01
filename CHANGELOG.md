# [Unreleased]
**Full Changelog**: https://github.com/ruby-go-gem/go-gem-wrapper/compare/v0.14.0...main

# [v0.14.0](https://github.com/ruby-go-gem/go-gem-wrapper/releases/tag/v0.14.0) - 2027-01-01

> [!WARNING]
> If you pass functions **written in C** to `ruby.RbDefineMethod` etc., wrap them with `ruby.CFunction`. Otherwise the Go stack leaks each time an exception is raised in them, and the process may finally crash.
>
> ```go
> // Before
> ruby.RbDefineMethod(klass, "name", C.rb_foo, 0)
>
> // After
> ruby.RbDefineMethod(klass, "name", ruby.CFunction(C.rb_foo), 0)
> ```
>
> `ruby.CFunction` isn't needed for methods **implemented in Go** and exported by cgo (functions with `//export`), even though they are also passed like `C.rb_foo`. Don't wrap them, because the Go stack leaks if an exception is raised in them.
>
> ```go
> //export rb_example_sum
> func rb_example_sum(_ C.VALUE, a C.VALUE, b C.VALUE) C.VALUE {
> 	// ...
> }
>
> // No changes are needed
> ruby.RbDefineSingletonMethod(rb_mExample, "sum", C.rb_example_sum, 2)
> ```
>
> See https://github.com/ruby-go-gem/go-gem-wrapper/pull/537 for details.
>
> Also, `recover()` in Go methods now catches Ruby exceptions. Panic again with values which aren't yours, otherwise the exceptions are lost.

## Go
### Bugfixes
* Fix Go stack leak when Ruby exceptions jump over Go frames by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/537
* Fix SEGV on alpine by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/255

### New Features
* Add `ruby.WithCallerThread` to call CRuby functions safely within goroutine by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/535

## Ruby
### Bugfixes
* Fix SEGV on alpine by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/255

### Other changes
* Bump uri from 1.1.3 to 1.1.4 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/533

## ruby_h_to_go
### Bugfixes
* Fix Go stack leak when Ruby exceptions jump over Go frames by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/537

## Other
### Other changes
* Update benchmark report with Ruby 4.0.7 by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/532
* Update benchmark report with Ruby 4.1 by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/531
* ci: bump ruby version on CI by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/530
* build(deps): bump ruby/setup-ruby from 1.351.0 to 1.353.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/540
* build(deps): bump softprops/action-gh-release from 3.0.6 to 3.1.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/538
* build(deps): bump golangci/golangci-lint-action from 9.3.0 to 10.0.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/539

**Full Changelog**: https://github.com/ruby-go-gem/go-gem-wrapper/compare/v0.13.0...v0.14.0

# [v0.13.0](https://github.com/ruby-go-gem/go-gem-wrapper/releases/tag/v0.13.0) - 2026-12-26
## Go
### New Features
* Support Ruby 4.1 by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/529

## Ruby
### New Features
* Support Ruby 4.1 by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/529

## ruby_h_to_go
### New Features
* Support Ruby 4.1 by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/529

## Other
### Other changes
* Bump ruby/setup-ruby from 1.346.0 to 1.349.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/523
* Bump step-security/harden-runner from 2.23.0 to 2.24.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/525
* Bump softprops/action-gh-release from 3.0.4 to 3.0.6 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/522
* Bump rubygems/release-gem from 1.4.2 to 1.5.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/524
* Bump step-security/harden-runner from 2.24.0 to 2.24.1 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/527
* Bump ruby/setup-ruby from 1.349.0 to 1.351.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/528

**Full Changelog**: https://github.com/ruby-go-gem/go-gem-wrapper/compare/v0.12.0...v0.13.0

# [v0.12.0](https://github.com/ruby-go-gem/go-gem-wrapper/releases/tag/v0.12.0) - 2026-12-22
## Go
### :bomb: Breaking changes
* Bump golang.org/x/tools from 0.42.0 to 0.54.0 (Requires Go 1.26+) by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/516

## Ruby
### Other changes
* Bump rubocop from 1.92.1 to 1.92.2 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/501
* Bump rake-compiler from 1.3.2 to 1.3.3 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/502
* Bump irb from 1.18.0 to 1.19.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/503
* Bump rubocop from 1.92.2 to 1.92.3 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/506
* Bump test-unit from 3.7.8 to 3.7.9 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/513
* Bump yard from 0.9.45 to 0.9.46 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/514
* Bump test-unit from 3.7.9 to 3.8.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/515
* Bump rubocop from 1.92.3 to 1.93.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/512
* Bump yard from 0.9.46 to 0.9.47 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/518
* Bump steep from 2.1.0 to 2.2.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/520
* Bump uri from 1.1.2 to 1.1.3 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/517
* Bump rake-compiler from 1.3.3 to 1.3.4 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/519

## ruby_h_to_go
* No changes

## Other
### Other changes
* Bump ruby/setup-ruby from 1.336.0 to 1.346.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/509
* Bump actions/setup-go from 7.0.0 to 7.1.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/510
* Bump step-security/harden-runner from 2.22.2 to 2.23.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/505
* Bump rubygems/release-gem from 1.4.1 to 1.4.2 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/508
* Bump softprops/action-gh-release from 3.0.3 to 3.0.4 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/507
* Update rbs_collection.lock.yaml by @ruby-go-gem-bot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/511

**Full Changelog**: https://github.com/ruby-go-gem/go-gem-wrapper/compare/v0.11.1...v0.12.0

# [v0.11.1](https://github.com/ruby-go-gem/go-gem-wrapper/releases/tag/v0.11.1) - 2026-11-07
## Go
### Other changes
* Bump rubocop from 1.82.1 to 1.84.1 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/406
* Bump github.com/stretchr/testify from 1.11.1 to 1.12.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/465
* Bump github.com/stretchr/testify from 1.12.0 to 1.12.1 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/469
* Bump rubocop from 1.89.0 to 1.90.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/474

## Ruby
### Other changes
* Bump action major version in example by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/385
* Bump test-unit from 3.7.3 to 3.7.5 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/392
* Bump rubocop from 1.82.0 to 1.82.1 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/393
* Bump test-unit from 3.7.5 to 3.7.7 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/396
* Bump rdoc from 7.0.3 to 7.1.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/400
* Bump rubocop-on-rbs from 1.8.0 to 1.9.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/401
* Bump rubocop from 1.82.1 to 1.84.1 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/406
* Bump irb from 1.16.0 to 1.17.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/408
* Bump rdoc from 7.1.0 to 7.2.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/411
* Bump rubocop from 1.84.1 to 1.84.2 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/412
* Bump rubocop-on-rbs from 1.9.0 to 1.9.1 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/413
* Bump rubocop from 1.84.2 to 1.85.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/416
* Bump rubocop from 1.85.0 to 1.85.1 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/417
* [CVE-2026-33210] Bump json from 2.19.1 to 2.19.2 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/420
* [CVE-2026-33946] Bump mcp from 0.8.0 to 0.9.2 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/421
* Bump rubocop from 1.85.1 to 1.86.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/422
* [CVE-2026-33169] Bump activesupport from 8.0.2 to 8.0.4.1 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/423
* [GHSA-3jfp-46x4-xgfj] Bump yard from 0.9.38 to 0.9.40 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/430
* Bump rubocop from 1.86.0 to 1.86.1 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/432
* Bump rubocop-on-rbs from 1.9.1 to 2.0.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/431
* [CVE-2026-41316] Bump erb from 6.0.2 to 6.0.4 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/433
* Bump rake from 13.3.1 to 13.4.2 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/434
* [CVE-2026-41493] Bump yard from 0.9.40 to 0.9.43 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/435
* Bump irb from 1.17.0 to 1.18.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/439
* Bump rubocop from 1.86.1 to 1.86.2 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/440
* Bump yard from 0.9.43 to 0.9.44 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/445
* Bump rubocop from 1.86.2 to 1.87.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/446
* Bump test-unit from 3.7.7 to 3.7.8 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/447
* Bump rubocop from 1.87.0 to 1.88.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/448
* [CVE-2026-54906] Bump concurrent-ruby from 1.3.6 to 1.3.7 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/454
* Bump rdoc from 7.2.0 to 8.0.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/455
* Bump rubocop from 1.88.0 to 1.88.1 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/456
* Bump rubocop from 1.88.1 to 1.88.2 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/457
* Bump yard from 0.9.44 to 0.9.45 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/458
* Bump rubocop from 1.88.2 to 1.89.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/466
* Bump ruby_header_parser from 0.5.0 to 0.5.1 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/470
* Bump rubocop_auto_corrector from 0.5.1 to 0.5.2 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/472
* Bump rspec-temp_dir from 1.1.2 to 1.1.3 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/476
* Bump rubocop from 1.89.0 to 1.90.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/474
* Bump steep from 2.0.0 to 2.1.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/479
* Bump rubocop_auto_corrector from 0.5.2 to 1.0.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/478
* Bump rubocop from 1.90.0 to 1.91.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/480
* Bump rubocop-on-rbs from 2.0.0 to 2.2.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/486
* Bump rdoc from 8.0.0 to 8.1.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/487
* Bump uri from 1.1.1 to 1.1.2 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/489
* Bump rake-compiler from 1.3.1 to 1.3.2 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/490
* Bump rubocop from 1.91.0 to 1.92.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/488
* Bump rubocop from 1.92.0 to 1.92.1 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/494

## ruby_h_to_go
* No changes

## Other
### Other changes
* Fix yard error at ruby 4.0 by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/386
* Update rbs_collection.lock.yaml by @ruby-go-gem-bot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/388
* Add _gem/README.md to yard by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/389
* Change default page displayed to the go_gem's README by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/390
* Tweak yard doc by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/391
* Bump ruby/setup-ruby from 1.276.0 to 1.277.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/394
* Update rbs_collection.lock.yaml by @ruby-go-gem-bot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/395
* Bump ruby/setup-ruby from 1.277.0 to 1.282.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/399
* Bump ruby/setup-ruby from 1.282.0 to 1.287.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/403
* Bump actions/checkout from 6.0.1 to 6.0.2 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/404
* Bump actions/setup-go from 6.1.0 to 6.2.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/402
* Update rbs_collection.lock.yaml by @ruby-go-gem-bot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/405
* Bump ruby/setup-ruby from 1.287.0 to 1.288.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/414
* Update rbs_collection.lock.yaml by @ruby-go-gem-bot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/415
* Bump ruby/setup-ruby from 1.288.0 to 1.299.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/425
* Bump act10ns/slack from cfcc30955fe9377f4f55e1079e5419ee1014269f to 2f01f46db9f41c75a04d93c6ce310bc51db7cb50 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/427
* Bump softprops/action-gh-release from 2.5.0 to 2.6.1 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/426
* Bump actions/setup-go from 6.2.0 to 6.4.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/424
* Bump ruby/setup-ruby from 1.299.0 to 1.306.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/436
* Bump softprops/action-gh-release from 2.6.1 to 3.0.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/437
* Update rbs_collection.lock.yaml by @ruby-go-gem-bot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/438
* Bump ruby/setup-ruby from 1.306.0 to 1.310.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/442
* Bump golangci/golangci-lint-action from 9.2.0 to 9.2.1 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/441
* Bump actions/labeler from 6.0.1 to 6.1.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/443
* Update rbs_collection.lock.yaml by @ruby-go-gem-bot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/444
* Bump ruby/setup-ruby from 1.310.0 to 1.315.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/452
* Bump actions/checkout from 6.0.2 to 7.0.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/451
* Bump actions/setup-go from 6.4.0 to 6.5.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/450
* Bump softprops/action-gh-release from 3.0.0 to 3.0.1 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/449
* Update rbs_collection.lock.yaml by @ruby-go-gem-bot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/453
* Bump actions/checkout from 7.0.0 to 7.0.1 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/463
* Bump actions/setup-go from 6.5.0 to 7.0.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/461
* Bump softprops/action-gh-release from 3.0.1 to 3.0.2 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/462
* Bump golangci/golangci-lint-action from 9.2.1 to 9.3.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/459
* Bump actions/labeler from 6.1.0 to 7.0.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/460
* Update rbs_collection.lock.yaml by @ruby-go-gem-bot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/464
* CI against for Go 1.27 by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/468
* Bump ruby/setup-ruby from 1.315.0 to 1.321.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/475
* Bump re-actors/alls-green from 1.2.2 to 1.3.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/473
* Bump coverallsapp/github-action from 2.3.7 to 2.3.8 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/471
* Update rbs_collection.lock.yaml by @ruby-go-gem-bot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/477
* Bump ruby/setup-ruby from 1.321.0 to 1.327.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/484
* Bump softprops/action-gh-release from 3.0.2 to 3.0.3 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/483
* Update rbs_collection.lock.yaml by @ruby-go-gem-bot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/485
* Bump ruby/setup-ruby from 1.327.0 to 1.336.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/491
* Update rbs_collection.lock.yaml by @ruby-go-gem-bot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/492
* Publish gem from GitHub Actions by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/495
* Remove legacy release workflow by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/499

**Full Changelog**: https://github.com/ruby-go-gem/go-gem-wrapper/compare/v0.11.0...v0.11.1

# [v0.11.0](https://github.com/ruby-go-gem/go-gem-wrapper/releases/tag/v0.11.0) - 2025-12-26
## Go
### New Features
* Support Ruby 4.0 by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/380

## Ruby
### New Features
* Support Ruby 4.0 by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/380

### Other changes
* Bump test-unit from 3.7.1 to 3.7.3 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/363
* Bump rspec-parameterized from 2.0.0 to 2.0.1 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/366
* Bump rspec-temp_dir from 1.1.1 to 1.1.2 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/364
* Bump rubocop_auto_corrector from 0.5.0 to 0.5.1 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/365
* Bump yard from 0.9.37 to 0.9.38 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/370
* Bump rake-compiler from 1.3.0 to 1.3.1 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/379
* Bump rubocop from 1.81.7 to 1.82.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/381
* Bump ruby_header_parser from 0.4.3 to 0.5.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/382

## ruby_h_to_go
### New Features
* Support Ruby 4.0 by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/380

## Other
### Other changes
* ci: Migrate pages workflow to sue445/workflows by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/369
* Bump actions/checkout from 6.0.0 to 6.0.1 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/373
* Bump softprops/action-gh-release from 2.4.2 to 2.5.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/372
* Bump golangci/golangci-lint-action from 9.1.0 to 9.2.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/374
* Bump ruby/setup-ruby from 1.268.0 to 1.270.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/376
* Bump ruby/setup-ruby from 1.270.0 to 1.276.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/383

**Full Changelog**: https://github.com/ruby-go-gem/go-gem-wrapper/compare/v0.10.2...v0.11.0

# [v0.10.2](https://github.com/ruby-go-gem/go-gem-wrapper/releases/tag/v0.10.2) - 2025-12-06

## Go
* No changes

## Ruby
### Other changes
* Bump ruby_header_parser from 0.4.2 to 0.4.3 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/358

## ruby_h_to_go
* No changes

## Other
### Other changes
* Bump actions/checkout from 5.0.1 to 6.0.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/357
* Update rbs_collection.lock.yaml by @ruby-go-gem-bot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/359

**Full Changelog**: https://github.com/ruby-go-gem/go-gem-wrapper/compare/v0.10.1...v0.10.2

# [v0.10.1](https://github.com/ruby-go-gem/go-gem-wrapper/releases/tag/v0.10.1) - 2025-11-30
## Go
* No changes

## Ruby
* No changes

## ruby_h_to_go
* No changes

## Other
### Other changes
* Removed patch_for_go_gem and updated "Getting started" with `bundle gem --ext=go` by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/353
* pinning :pushpin: by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/354
* Release gem from GitHub Actions by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/355
* Revert "Release gem from GitHub Actions" by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/356

* **Full Changelog**: https://github.com/ruby-go-gem/go-gem-wrapper/compare/v0.10.0...v0.10.1

# [v0.10.0](https://github.com/ruby-go-gem/go-gem-wrapper/releases/tag/v0.10.0) - 2025-11-19
## Go
* No changes

## Ruby
### New Features
* Add `mod_tidy` task to `go_gem/rake_task` by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/350

### Other changes
* Bump rubocop from 1.80.2 to 1.81.1 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/336
* Bump uri from 1.0.3 to 1.0.4 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/337
* Bump rubocop from 1.81.1 to 1.81.6 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/340
* Bump rspec from 3.13.1 to 3.13.2 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/341
* Bump rubocop from 1.81.6 to 1.81.7 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/342
* Bump rake from 13.3.0 to 13.3.1 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/344
* Bump uri from 1.0.4 to 1.1.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/343
* Bump uri from 1.1.0 to 1.1.1 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/347
* Bump test-unit from 3.7.0 to 3.7.1 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/346
* Tweak task desc in `go_gem/rake_task` by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/351

## ruby_h_to_go
* No changes

## Other
### Other changes
* Update rbs_collection.lock.yaml by @ruby-go-gem-bot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/335
* Update rbs_collection.lock.yaml by @ruby-go-gem-bot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/339
* Bump golangci/golangci-lint-action from 8 to 9 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/345
* Update rbs_collection.lock.yaml by @ruby-go-gem-bot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/349

**Full Changelog**: https://github.com/ruby-go-gem/go-gem-wrapper/compare/v0.9.0...v0.10.0

# [v0.9.0](https://github.com/ruby-go-gem/go-gem-wrapper/releases/tag/v0.9.0) - 2025-09-28
## Go
### :bomb: Breaking changes
* Requires Go 1.24+ by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/334

### Other changes
* Bump github.com/stretchr/testify from 1.10.0 to 1.11.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/326
* Bump github.com/stretchr/testify from 1.11.0 to 1.11.1 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/327

## Ruby
### Other changes
* Bump rubocop from 1.79.2 to 1.80.1 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/328
* Bump rubocop from 1.80.1 to 1.80.2 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/332

## ruby_h_to_go
* No changes

## Other
### Other changes
* Bump actions/upload-pages-artifact from 3 to 4 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/325
* Update rbs_collection.lock.yaml by @ruby-go-gem-bot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/329
* Bump actions/setup-go from 5 to 6 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/330
* Bump actions/labeler from 5 to 6 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/331
* Run govulncheck on CI by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/333

**Full Changelog**: https://github.com/ruby-go-gem/go-gem-wrapper/compare/v0.8.0...v0.9.0

# [v0.8.0](https://github.com/ruby-go-gem/go-gem-wrapper/releases/tag/v0.8.0) - 2025-08-17
## Go
### New Features
* Impl `RB_GC_GUARD` by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/323

## Ruby
### Other changes
* Bump rake-compiler from 1.2.9 to 1.3.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/296
* Bump rubocop from 1.75.2 to 1.75.3 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/297
* Bump serverspec from 2.42.3 to 2.43.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/298
* Bump rubocop from 1.75.3 to 1.75.4 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/302
* Bump rspec-parameterized from 1.0.2 to 2.0.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/301
* Bump rubocop from 1.75.4 to 1.75.5 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/303
* Bump rubocop from 1.75.5 to 1.75.6 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/304
* Bump rubocop from 1.75.6 to 1.75.7 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/305
* Bump rspec from 3.13.0 to 3.13.1 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/308
* Bump rubocop from 1.75.7 to 1.75.8 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/309
* Bump rake from 13.2.1 to 13.3.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/307
* Bump rubocop from 1.75.8 to 1.76.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/310
* Bump rubocop from 1.76.0 to 1.76.1 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/311
* Bump rubocop from 1.76.1 to 1.77.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/312
* Bump test-unit from 3.6.8 to 3.7.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/314
* Bump rubocop from 1.77.0 to 1.78.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/315
* Bump rubocop from 1.78.0 to 1.79.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/316
* Bump rubocop from 1.79.0 to 1.79.1 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/318
* Bump rubocop from 1.79.1 to 1.79.2 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/320

## ruby_h_to_go
* No changes

## Other
### Other changes
* Update rbs_collection.lock.yaml by @ruby-go-gem-bot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/299
* Bump golangci/golangci-lint-action from 7 to 8 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/300
* Update rbs_collection.lock.yaml by @ruby-go-gem-bot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/306
* Update rbs_collection.lock.yaml by @ruby-go-gem-bot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/313
* Update rbs_collection.lock.yaml by @ruby-go-gem-bot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/317
* doc: Add limitation by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/324

**Full Changelog**: https://github.com/ruby-go-gem/go-gem-wrapper/compare/v0.7.3...v0.8.0

# [v0.7.3](https://github.com/ruby-go-gem/go-gem-wrapper/releases/tag/v0.7.3) - 2025-04-12
## Go
* No changes

## Ruby
### Other changes
* Bump rubocop from 1.72.2 to 1.73.2 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/282
* Bump json from 2.10.1 to 2.10.2 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/284
* Bump rubocop from 1.73.2 to 1.74.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/285
* Bump steep from 1.9.4 to 1.10.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/287
* Bump rubocop from 1.74.0 to 1.75.1 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/289
* Bump rubocop from 1.75.1 to 1.75.2 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/292
* Bump test-unit from 3.6.7 to 3.6.8 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/293

## ruby_h_to_go
* No changes

## Other
### Other changes
* Bump golangci/golangci-lint-action from 6 to 7 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/288
* Update rbs_collection.lock.yaml by @ruby-go-gem-bot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/290
* Bump actions/create-github-app-token from 1 to 2 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/291

**Full Changelog**: https://github.com/ruby-go-gem/go-gem-wrapper/compare/v0.7.2...v0.7.3

# [v0.7.2](https://github.com/ruby-go-gem/go-gem-wrapper/releases/tag/v0.7.2) - 2025-03-07
## Go
### Bugfixes
* Treat `RSTRING_END` return value as a `char*` instead of `string` by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/281

### Other changes
* Fix typo in godoc by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/280

## Ruby
* No changes

## ruby_h_to_go
### Bugfixes
* Treat `RSTRING_END` return value as a `char*` instead of `string` by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/281

## Other
### Other changes
* Update rbs_collection.lock.yaml by @ruby-go-gem-bot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/277
* [CVE-2025-27221] Upgrade to uri 1.0.3 by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/278

**Full Changelog**: https://github.com/ruby-go-gem/go-gem-wrapper/compare/v0.7.1...v0.7.2

# [v0.7.1](https://github.com/ruby-go-gem/go-gem-wrapper/releases/tag/v0.7.1) - 2025-02-26
## Go
### Bugfixes
* Fixed https://pkg.go.dev/ didn't generate documentation for auto-generated code by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/276

### Other changes
* Bump rubocop from 1.71.2 to 1.72.1 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/274

## Ruby
### Other changes
* Bump rubocop from 1.70.0 to 1.71.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/261
* Bump rubocop from 1.71.0 to 1.71.1 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/263
* Bump steep from 1.9.3 to 1.9.4 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/267
* Bump rubocop from 1.71.1 to 1.71.2 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/268
* Bump rubocop from 1.71.2 to 1.72.1 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/274
* Bump rubocop from 1.72.1 to 1.72.2 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/275

## ruby_h_to_go
### Bugfixes
* Fixed https://pkg.go.dev/ didn't generate documentation for auto-generated code by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/276

## Other
### Other changes
* Update rbs_collection.lock.yaml by @ruby-go-gem-bot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/262

**Full Changelog**: https://github.com/ruby-go-gem/go-gem-wrapper/compare/v0.7.0...v0.7.1

# [v0.7.0](https://github.com/ruby-go-gem/go-gem-wrapper/releases/tag/v0.7.0) - 2025-01-24
## Go
* No changes

## Ruby
### New Features
* Add `go_build_args` to `GoGem::Mkmf#create_go_makefile` by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/260

### Other changes
* Update example for golangci-lint  by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/246
* Bump rubocop from 1.69.2 to 1.70.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/251
* Refactor go_gem by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/259

## ruby_h_to_go
* No changes

## Other
### Other changes
* Update rbs_collection.lock.yaml by @ruby-go-gem-bot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/248

**Full Changelog**: https://github.com/ruby-go-gem/go-gem-wrapper/compare/v0.6.0...v0.7.0

# [v0.6.0](https://github.com/ruby-go-gem/go-gem-wrapper/releases/tag/v0.6.0) - 2025-01-07
## Go
### New Features
* Support Ruby 3.4 by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/244

## Ruby
### New Features
* Support Ruby 3.4 by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/244

### Other changes
* Bump test-unit from 3.6.4 to 3.6.5 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/229
* Bump steep from 1.9.0 to 1.9.1 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/231
* Bump rubocop from 1.69.1 to 1.69.2 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/230
* Bump test-unit from 3.6.5 to 3.6.7 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/237
* Bump steep from 1.9.1 to 1.9.2 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/238
* Bump steep from 1.9.2 to 1.9.3 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/240
* Bump rake-compiler from 1.2.8 to 1.2.9 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/243

## ruby_h_to_go
### New Features
* Support Ruby 3.4 by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/244

## Other
### Other changes
* Update rbs_collection.lock.yaml by @ruby-go-gem-bot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/242

**Full Changelog**: https://github.com/ruby-go-gem/go-gem-wrapper/compare/v0.5.1...HEAD

# [v0.5.1](https://github.com/ruby-go-gem/go-gem-wrapper/releases/tag/v0.5.1) - 2024-12-15
## Go
### Other changes
* Change arg of `rb_gc_register_address` and `rb_gc_unregister_address` to in_ref by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/228

## Ruby
### Other changes
* Bump test-unit from 3.6.3 to 3.6.4 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/225
* Bump rubocop from 1.68.0 to 1.69.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/224
* Bump rubocop from 1.69.0 to 1.69.1 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/227
* Bump steep from 1.8.3 to 1.9.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/226

## ruby_h_to_go
* No changes

## Other
### Other changes
* Update rbs_collection.lock.yaml by @ruby-go-gem-bot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/223

**Full Changelog**: https://github.com/ruby-go-gem/go-gem-wrapper/compare/v0.5.0...v0.5.1

# [v0.5.0](https://github.com/ruby-go-gem/go-gem-wrapper/releases/tag/v0.5.0) - 2024-11-26
## Go
### Other changes
* Bump github.com/stretchr/testify from 1.9.0 to 1.10.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/221

## Ruby
### New Features
* Define `build_envs` task at `GoGem::RakeTask` by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/222

### Other changes
* Bump test-unit from 3.6.2 to 3.6.3 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/220

## ruby_h_to_go
* No changes

## Other
* No changes

**Full Changelog**: https://github.com/ruby-go-gem/go-gem-wrapper/compare/v0.4.0...v0.5.0

# [v0.4.0](https://github.com/ruby-go-gem/go-gem-wrapper/releases/tag/v0.4.0) - 2024-11-24
## Go
### New Features
* Add `RARRAY_` functions by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/219

## Ruby
* No changes

## ruby_h_to_go
### Bugfixes
* Fix cannot load such file -- ruby_h_to_go/cli (LoadError) in `rake ruby_h_to_go` by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/218

## Other
### Bugfixes
* Suppress empty content in CHANGELOG by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/216

### Other changes
* Tweak doc by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/217

**Full Changelog**: https://github.com/ruby-go-gem/go-gem-wrapper/compare/v0.3.0...v0.4.0

# [v0.3.0](https://github.com/ruby-go-gem/go-gem-wrapper/releases/tag/v0.3.0) - 2024-11-21
## Go
* No changes

## Ruby
### New Features
* Add rbs to `go_gem` gem by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/215
* Add rake task helper for go by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/214

## ruby_h_to_go
* No changes

## Other
### Bugfixes
* Fix changelog_generator on CI by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/212

**Full Changelog**: https://github.com/ruby-go-gem/go-gem-wrapper/compare/v0.2.4...v0.3.0

# [v0.2.4](https://github.com/ruby-go-gem/go-gem-wrapper/releases/tag/v0.2.4) - 2024-11-16
## Go
* No changes

## Ruby
### Other changes
* Strictly `source_code_uri` for rubygems.org by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/209
* Rename directories not related to Go build by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/208
* Bump rspec-its from 1.3.1 to 2.0.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/207
* Bump rubocop from 1.67.0 to 1.68.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/206
* Bump steep from 1.8.2 to 1.8.3 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/205

## ruby_h_to_go
* No changes

## Other
### Other changes
* Tweak doc by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/204
* Write doc by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/203

**Full Changelog**: https://github.com/ruby-go-gem/go-gem-wrapper/compare/v0.2.3...v0.2.4

# [v0.2.3](https://github.com/ruby-go-gem/go-gem-wrapper/releases/tag/v0.2.3) - 2024-11-02
## Go
* No changes

## Ruby
* No changes

## ruby_h_to_go
* No changes

## Other
### Bugfixes
* Fix release workflow by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/201

**Full Changelog**: https://github.com/ruby-go-gem/go-gem-wrapper/compare/v0.2.3.alpha1...v0.2.3

# [v0.2.3.alpha1](https://github.com/ruby-go-gem/go-gem-wrapper/releases/tag/v0.2.3.alpha1) - 2024-11-02
## Go
* No changes

## Ruby
* No changes

## ruby_h_to_go
* No changes

## Other
### Other changes
* Fix release workflow by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/200

**Full Changelog**: https://github.com/ruby-go-gem/go-gem-wrapper/compare/v0.2.2...HEAD

# [v0.2.2](https://github.com/ruby-go-gem/go-gem-wrapper/releases/tag/v0.2.2) - 2024-11-02
## Go
* No changes

## Ruby
* No changes

## ruby_h_to_go
* No changes

## Other
### Bugfixes
* Fix release workflow by @sue445 in https://github.com/ruby-go-gem/go-gem-wrapper/pull/199

### Other changes

**Full Changelog**: https://github.com/ruby-go-gem/go-gem-wrapper/compare/v0.2.1...HEAD

# [v0.2.1](https://github.com/ruby-go-gem/go-gem-wrapper/releases/tag/v0.2.1) - 2024-11-02
## Go
* No changes

## Ruby
### Other changes
* Bump rspec-its from 1.3.0 to 1.3.1 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/192
* Bump steep from 1.8.1 to 1.8.2 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/193
* Bump ruby_header_parser from 0.1.0 to 0.2.0 by @dependabot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/191

## ruby_h_to_go
* No changes

## Other
### Other changes
* Update rbs_collection.lock.yaml by @ruby-go-gem-bot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/198
* Update rbs_collection.lock.yaml by @ruby-go-gem-bot in https://github.com/ruby-go-gem/go-gem-wrapper/pull/190

**Full Changelog**: https://github.com/ruby-go-gem/go-gem-wrapper/compare/v0.2.0...HEAD

# [v0.2.0](https://github.com/ruby-go-gem/go-gem-wrapper/releases/tag/v0.2.0) - 2024-10-20
## go-module
* Transfer to ruby-go-gem org https://github.com/ruby-go-gem/go-gem-wrapper/pull/188

## go_gem
* Transfer to ruby-go-gem org https://github.com/ruby-go-gem/go-gem-wrapper/pull/188
* Update dependencies

## ruby_h_to_go
* Migrate to gemified ruby_header_parser https://github.com/ruby-go-gem/go-gem-wrapper/pull/185

# [v0.1.0](https://github.com/ruby-go-gem/go-gem-wrapper/releases/tag/v0.1.0) - 2024-10-09
* Initial release

# Benchmark
## Ruby's [Ractor](https://docs.ruby-lang.org/en/master/ractor_md.html) vs Ruby's [Fiber](https://docs.ruby-lang.org/en/master/Fiber.html) vs Go's [goroutine](https://go.dev/tour/concurrency/1)
Benchmark with [tak function](https://en.wikipedia.org/wiki/Tak_(function)) [^tak]

[^tak]: https://www.ruby-lang.org/en/news/2020/12/25/ruby-3-0-0-released/

```bash
$ ruby tarai.rb
go version go1.27.4 darwin/arm64
ruby 4.0.7 (2026-09-15 revision 229531a6cf) +PRISM [arm64-darwin27]
Warming up --------------------------------------
    Ruby: sequential     1.000 i/100ms
        Ruby: Ractor     1.000 i/100ms
         Ruby: Fiber     1.000 i/100ms
      Go: sequential     1.000 i/100ms
       Go: goroutine     1.000 i/100ms
Calculating -------------------------------------
    Ruby: sequential      0.017 (± 0.0%) i/s    (58.80 s/i) -      1.000 in  58.796513s
        Ruby: Ractor      0.065 (± 0.0%) i/s    (15.45 s/i) -      1.000 in  15.448049s
         Ruby: Fiber      0.017 (± 0.0%) i/s    (58.62 s/i) -      1.000 in  58.622545s
      Go: sequential      0.337 (± 0.0%) i/s     (2.96 s/i) -      2.000 in   5.926451s
       Go: goroutine      1.252 (± 0.0%) i/s  (798.46 ms/i) -      7.000 in   5.589247s

Comparison:
   Go: goroutine:        1.3 i/s
  Go: sequential:        0.3 i/s - 3.71x  slower
    Ruby: Ractor:        0.1 i/s - 19.35x  slower
     Ruby: Fiber:        0.0 i/s - 73.42x  slower
Ruby: sequential:        0.0 i/s - 73.64x  slower
```

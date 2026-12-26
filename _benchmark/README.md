# Benchmark
## Ruby's [Ractor](https://docs.ruby-lang.org/en/master/ractor_md.html) vs Ruby's [Fiber](https://docs.ruby-lang.org/en/master/Fiber.html) vs Go's [goroutine](https://go.dev/tour/concurrency/1)
Benchmark with [tak function](https://en.wikipedia.org/wiki/Tak_(function)) [^tak]

[^tak]: https://www.ruby-lang.org/en/news/2020/12/25/ruby-3-0-0-released/

```bash
$ ruby tarai.rb
go version go1.27.4 darwin/arm64
ruby 4.1.0 (2026-12-25 revision 149c31e378) +PRISM [arm64-darwin27]
Warming up --------------------------------------
    Ruby: sequential     1.000 i/100ms
        Ruby: Ractor     1.000 i/100ms
         Ruby: Fiber     1.000 i/100ms
      Go: sequential     1.000 i/100ms
       Go: goroutine     1.000 i/100ms
Calculating -------------------------------------
    Ruby: sequential      0.017 (± 0.0%) i/s    (58.20 s/i) -      1.000 in  58.196267s
        Ruby: Ractor      0.062 (± 0.0%) i/s    (16.12 s/i) -      1.000 in  16.118791s
         Ruby: Fiber      0.017 (± 0.0%) i/s    (57.66 s/i) -      1.000 in  57.661779s
      Go: sequential      0.338 (± 0.0%) i/s     (2.96 s/i) -      2.000 in   5.921631s
       Go: goroutine      1.274 (± 0.0%) i/s  (784.86 ms/i) -      7.000 in   5.494002s

Comparison:
   Go: goroutine:        1.3 i/s
  Go: sequential:        0.3 i/s - 3.77x  slower
    Ruby: Ractor:        0.1 i/s - 20.54x  slower
     Ruby: Fiber:        0.0 i/s - 73.47x  slower
Ruby: sequential:        0.0 i/s - 74.15x  slower
```

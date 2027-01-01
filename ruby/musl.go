//go:build musl

package ruby

// NOTE: `-Wl,-T` isn't allowed by cgo by default, so go_gem sets CGO_LDFLAGS_ALLOW.

/*
#cgo LDFLAGS: -Wl,-T,${SRCDIR}/musl.ld
*/
import "C"

/*
 * Move the constructor of the Go runtime (_rt0_*_lib) out of .init_array so that musl.c can call it with valid arguments.
 * This augments the default linker script because of INSERT.
 */
SECTIONS
{
  .go_init_array : ALIGN(8)
  {
    go_gem_init_array_start = .;
    KEEP(*go.o(.init_array .init_array.*))
    go_gem_init_array_end = .;
  }
}
INSERT BEFORE .init_array;

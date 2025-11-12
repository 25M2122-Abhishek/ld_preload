$ gcc -fPIC -shared -o libmalloc-hook.so malloc-hook.c -ldl

$ gcc -o victim victim.c

$ LD_DEBUG=libs LD_PRELOAD=./libmalloc-hook.so ./victim
/*
    -fPIC
    Generate position-independent code (PIC). Shared libraries must be position-independent so they can be loaded at any address in another process’ address space without relocation problems. Use this for x86_64 (and mandatory for most modern ABIs).
    If you omit -fPIC you’ll get relocation errors or poor performance from runtime relocations.

    -shared
    Tell the compiler/linker to produce a shared object (.so) instead of an executable. This creates a dynamically loadable library that the dynamic loader (ld-linux) can map into a process.

    -ldl
    Link against libdl (the dynamic linking library). You need this because your code calls dlsym, dlopen, or other dl* functions; their implementations live in libdl.so. If you forget -ldl you’ll get undefined reference errors for dlsym at link time.
*/

$ ldd victim
/*
    linux-vdso.so.1 (0x00007ff...)
	libc.so.6 => /lib/x86_64-linux-gnu/libc.so.6 (...)
	/lib64/ld-linux-x86-64.so.2 (...)

    This shows it’s dynamically linked — it depends on external shared libraries.
    When you run ./victim, the dynamic loader:
    Loads your binary.
    Loads libc.so.6 and other .sos.
    Resolves function symbols (like malloc).
    Transfers control to main().
    During this process, the loader also respects environment variables like LD_PRELOAD.


    $ gcc -static victim.c -o victim_static

    $ ldd victim_static 
	not a dynamic executable

    $ LD_DEBUG=libs LD_PRELOAD=./libmalloc-hook.so ./victim_static
    LD_PRELOAD was ignored (no loader to interpret it).
*/
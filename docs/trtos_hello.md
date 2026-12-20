covers: `src/trtos_hello.c`

# trtos_hello
The demo window client: a title, a counter and a button, written with the toolkit (the `trtui` repo). It needs the window manager: run alone it exits with status 1. Its name keeps the `trtos_` prefix because it ships as part of the system.

It is also the program the image builds both dynamically linked and statically (`trtos_hello_static`, test image only), to keep static linking working.

## Tests
`trtos-image`'s `test_init.js` runs `trtos_hello` and `trtos_hello_static` as window clients over pipes it creates: configure, first frame, hover, press, click, close. `test_boot.py` runs it inside the window manager.

## HServ

This is a simple HTTP server written entirely in C using the socket API in linux. 

Currently only works on Linux, I am using WSL with Ubuntu to work on this project. 

To build it, just ```make``` in the root directory from the terminal, the compiler will generate some warnings which I will fix in future.

Options for make:
- `make release` : for release build, binary file is  `build/release/server`
- `make debug`: for debug build (with debug symbols and zero optimization), binary file is `build/debug/server`
- `make clean`: for cleaning the build folder

Options for Use:
- Server listens on `localhost:4221`
- `localhost:4221/echo/<text>` returns the the <text> back as the response
- `localhost:4221/content/<file-name>` sends the file in the response body if it exists, otherwise sends a 404 error

**Note** : I'll be updating the project and the readme in the coming days, this is very early
build:
	gcc main.c -o framebuffer $$(pkg-config --cflags --libs sdl3)

run: 
	./framebuffer

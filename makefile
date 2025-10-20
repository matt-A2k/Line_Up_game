CC=gcc
sdl=-lSDL2
name=Line_Up
debug=-g
img=-lm

$(name):main.o setup.o image_texture.o graphics.o model_loader.o
	$(CC) $(debug) $(img) $^ $(sdl) -o $@

main.o:main.c
	$(CC) $(debug) -lm -c -o $@ $<

setup.o:setup.c
	$(CC) $(debug) -c -o $@ $<

image_texture.o:image_texture.c
	$(CC) $(debug) $(img) -c -o $@ $<

graphics.o:graphics.c
	$(CC) $(debug) -c -o $@ $<

model_loader.o:model_loader.c
	$(CC) $(debug) -c -o $@ $<

run:$(name)
	./$<

clean:
	rm *.o $(name)

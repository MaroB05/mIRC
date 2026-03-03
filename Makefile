name=mhttp
compile:
	mkdir -p build/
	gcc ./src/main.c -g -o ./build/$(name)
	gcc ./src/client.c -g -o ./build/client

run:
	./build/mhttp

debug:
	gdb ./build/mhttp

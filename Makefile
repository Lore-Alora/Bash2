
bash2: bash_2.c commands.c
	gcc bash_2.c commands.c -o bash2
	./bash2
run:
	./bash2

# for mac hopefully works
bash2c: bash_2.c commands.c
	clang -arch x85_64 -g -O0 bash_2.c commands.c bash2c
	./bash2c
runc:
	./bash2c

.PHONY: clean

clean:
	-rm -f *.o my_executable
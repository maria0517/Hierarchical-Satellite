EXEC = tema2

# Fișierele sursă
SRCS = main.c satelites.c

build:
	gcc -Wall -Wextra -std=c99 -o $(EXEC) $(SRCS)

run: build
	./$(EXEC)

clean:
	rm -f $(EXEC)

.PHONY: clean
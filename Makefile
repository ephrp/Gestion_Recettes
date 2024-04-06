CC = gcc
CFLAGS = -Wall -Wextra

EXE = recherche
SOURCES = list.c stats.c recherche.c main.c
OBJECTS = $(SOURCES:.c=.o)

all: $(EXE)

$(EXE): $(OBJECTS)
	$(CC) $(CFLAGS) $^ -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(EXE)
html:
	pandoc -s -o README.html --css=./misc/github-pandoc.css --quiet README.md

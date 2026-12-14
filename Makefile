# Compilatore e flag richiesti dalle specifiche
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -Iinclude -g

# File sorgenti, header (dipendenze) e file oggetto
SRC = $(wildcard src/*.c)
DEPS = $(wildcard include/*.h)
OBJ = $(SRC:.c=.o)

# Nome dell'eseguibile
TARGET = sopravvivenza.out

# Regola di default quando scrivi solo "make"
all: $(TARGET)

# Collega i file oggetto per creare l'eseguibile finale
$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

# Compila ogni .c nel corrispondente .o (ricompila se cambia un .h)
%.o: %.c $(DEPS)
	$(CC) $(CFLAGS) -c -o $@ $<

# Regola per pulire il progetto dai file compilati
clean:
	rm -f $(OBJ) $(TARGET)

# Regola per generare la documentazione
doc:
	doxygen Doxyfile

# Indica che queste parole non sono nomi di file
.PHONY: all clean doc
CC      = gcc
CFLAGS  = -Wall -O -g -Iinclude
LDFLAGS = -lsmartcard_borne_x64

SRCDIR  = src
SRCS    = $(SRCDIR)/lecteurcarte.c $(SRCDIR)/borne.c $(SRCDIR)/affichage.c \
          $(SRCDIR)/Base_Donnee.c $(SRCDIR)/Generateur_Save.c $(SRCDIR)/Voyant.c \
          $(SRCDIR)/timer.c $(SRCDIR)/Prise_Trape.c $(SRCDIR)/Bouton.c
OBJS    = $(SRCS:.c=.o)
TARGET  = borne

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS) $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean

CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g
LIBS = -liw
TARGET = scanner
SRCS = main.c wifi_scanner.c analysis.c 
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) $(LIBS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

run: all
	sudo ./$(TARGET)
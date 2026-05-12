CC = gcc
CFLAGS = -Wall -Wextra -O3
LDFLAGS = -lm
TARGET = calculator

all: $(TARGET)

$(TARGET): Calculator.c
	$(CC) $(CFLAGS) Calculator.c -o $(TARGET) $(LDFLAGS)

clean:
	rm -f $(TARGET) *.exe history.txt
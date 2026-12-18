CC = gcc-mp-13
SDKROOT := $(shell xcrun --show-sdk-path)
CFLAGS = -Wall -isysroot $(SDKROOT) -I/opt/local/include
LDFLAGS = -L/opt/local/lib -Wl,-rpath,/opt/local/lib -lXaw -lXmu -lXt -lX11

TARGET = xawtest
SRC = main.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC) $(LDFLAGS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

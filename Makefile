CC=dcc
TARGET=coin_mc

all:
	$(CC) src/coin_mc.c -o $(TARGET) -lm

clean:
	rm -f $(TARGET)

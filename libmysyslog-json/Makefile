CC := gcc
CFLAGS := -Wall -Wextra -Werror -O2 -fPIC
TARGET := libmysyslog-json.so

all: $(TARGET)

$(TARGET): src/driver_json.c
	$(CC) $(CFLAGS) -shared -o $@ $^ -ljson-c

clean:
	rm -f $(TARGET) src/*.o

deb:
	dpkg-buildpackage -us -uc -b

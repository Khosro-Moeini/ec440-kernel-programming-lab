obj-m := sys_enter_probe.o

KDIR ?= /lib/modules/$(shell uname -r)/build

all: module victim

module:
	$(MAKE) -C $(KDIR) M=$(CURDIR) modules

victim: victim.c
	$(CC) -Wall -Wextra -O2 -o $@ $<

clean:
	$(MAKE) -C $(KDIR) M=$(CURDIR) clean
	rm -f victim victim_file.txt

.PHONY: all module clean

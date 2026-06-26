obj-m := asn1_test.o
asn1_test-y := test_seqvsof.asn1.o test_decoder.o test_module.o

KERNELDIR ?= /lib/modules/$(shell uname -r)/build
ASN1_COMPILER := $(PWD)/test_asn1_compiler

default: test_seqvsof.asn1.c test_seqvsof.asn1.h
	$(MAKE) -C $(KERNELDIR) M=$(PWD) modules

test_seqvsof.asn1.c test_seqvsof.asn1.h: test_seqvsof.asn1 $(ASN1_COMPILER)
	$(ASN1_COMPILER) test_seqvsof.asn1 test_seqvsof.asn1.c test_seqvsof.asn1.h

$(ASN1_COMPILER): test_asn1_compiler.c
	gcc -O2 -Wall -I$(KERNELDIR)/include -I$(KERNELDIR)/arch/x86/include/generated -I$(KERNELDIR)/arch/x86/include -o $@ $<

.PRECIOUS: test_seqvsof.asn1.c test_seqvsof.asn1.h

clean:
	$(MAKE) -C $(KERNELDIR) M=$(PWD) clean
	rm -f $(ASN1_COMPILER) test_seqvsof.asn1.c test_seqvsof.asn1.h

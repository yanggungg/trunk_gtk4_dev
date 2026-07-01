# modify this path
#nfhost := ~/filesys_ipx/NFDVR
nfhost := ../../../..

TARGET := log

Language := nf_multilang_string_utf8.txt
SCRIPT := parse2web.pl
LangPath := $(nfhost)/data/lang/$(Language)
LangJsPath := ../../htdocs/language
LangjsonPath := ../../htdocs/language

.PHONY: install clean

all: $(TARGET)

$(TARGET): $(SCRIPT) $(Language)
	echo "Parse Language File"
	./parse2web.pl 
	./parse2json.pl 
	cp -v *.js $(LangJsPath)
	cp -r ./newlang/* $(LangjsonPath)

$(Language): $(LangPath)
	cp -v $< $@

clean:
	rm -f $(Language)
	rm -f *.js
	rm -f $(TARGET)
	rm -rf newlang/*
	rm -f log hash log logjson


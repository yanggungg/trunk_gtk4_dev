# modify this path
#nfhost := ~/filesys_ipx/NFDVR
nfhost := ../../..

TARGET := log

Language := nf_multilang_string_utf8.txt
SCRIPT := parse2webra2.pl
LangPath := $(nfhost)/data/lang/$(Language)
LangJsPath := ../../htdocs/language
LangjsonPath := ../../htdocs/language

.PHONY: install clean

all: $(TARGET)

$(TARGET): $(SCRIPT) $(Language)
	mkdir -p newlang
	../perl/cpandep.sh 'Tie::IxHash' 'Text::CSV_XS'
	echo "Parse Language File"
	../perl/runpl.sh ./$(SCRIPT)

install:
	mkdir -p $(LangjsonPath)
	cp -r ./newlang/* $(LangjsonPath)

$(Language): $(LangPath)
	cp -v $< $@

.INTERMEDIATE: $(LangPath)

clean:
	rm -f $(Language)
	rm -f *.js
	rm -f $(TARGET)
	rm -rf newlang
	rm -f log hash log logjson


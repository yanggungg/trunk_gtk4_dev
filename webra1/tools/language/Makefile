# modify this path
#nfhost := ~/filesys_ipx/NFDVR
nfhost := ../../..

TARGET := log

Language := nf_multilang_string_utf8.txt
SCRIPT := parse2web.pl
LangPath := $(nfhost)/data/lang/$(Language)
LangJsPath := ../../htdocs/language
LangjsonPath := ../../htdocs/language

.PHONY: install clean

all: $(TARGET)

$(TARGET): $(SCRIPT) $(Language)
	./cpandep.sh 'Tie::IxHash' 'Text::CSV_XS'
	echo "Parse Language File"
	PERL5LIB="${HOME}/perl5/lib/perl5" ./parse2web.pl
	PERL5LIB="${HOME}/perl5/lib/perl5" ./parse2json.pl
	cp -v *.js $(LangJsPath)
	cp -r ./newlang/* $(LangjsonPath)

$(Language): $(LangPath)
	cp -v $< $@

.INTERMEDIATE: $(LangPath)

clean:
	rm -f $(Language)
	rm -f *.js
	rm -f $(TARGET)
	rm -rf newlang/*
	rm -f log hash log logjson


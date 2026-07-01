CWD := $(shell /bin/pwd)

.PHONY: all LINTTOOL JSONLINT JSONLINT

Q=@

SOURCES = $(shell find . -name '*.json')
TARGET_DIR=$(CWD)/../cgi-bin
TARGETS := $(addprefix $(TARGET_DIR)/, $(SOURCES))

all: LINTTOOL JSONLINT

LINTTOOL:
	$(Q)$(CWD)/../tools/perl/cpandep.sh JSON::XS

JSONLINT: $(TARGETS)

$(TARGETS): $(TARGET_DIR)/%: %
	$(Q)echo "lint and compressing json file $<, copying to $@"
	$(Q)mkdir -p `dirname $@`
	$(Q)$(CWD)/../tools/perl/runpl.sh json_xs -f json -t json < $< > $@ || ( rm -f $@; false)

clean:
	$(Q)rm -rf $(TARGETS)


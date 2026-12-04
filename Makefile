all:  Bin/trapped

BIN_DIR    = Bin
SRC_DIR    = Src
HEADER_DIR = Inc
SRC_FILES  = parse main
SRC_C      = $(addprefix $(SRC_DIR)/,    $(addsuffix .c, $(SRC_FILES)))
SRC_H      = $(addprefix $(HEADER_DIR)/, $(addsuffix .h, $(SRC_FILES)))


Bin/trapped: $(SRC_C) $(SRC_H)
	echo $(SRC_C) $(SRC_H)

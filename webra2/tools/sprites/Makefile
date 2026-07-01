# modify this path
#WEBRA_HTDOCS := ~/filesys_ipx/NFDVR

WEBRA_HTDOCS := ../../web/app-webra2

TARGET := config.rb

output := output
input := images/sprites
filename := sprites
.PHONY: clean_tmp

all: .sprited

clean_image:
	@rm -rf $(WEBRA_HTDOCS)/styles/sprites/images/*

make_dir:
	mkdir -p $(input)
	mkdir -p $(output)
	mkdir -p $(WEBRA_HTDOCS)/styles/sprites


.sprited:
	@echo -e "\033[32m RUN Compass Image Sprites.\033[0m"
	@make clean_image
	@make release_ptz
	@make release_toolbar
	@make release_timeline
	@make release_search
	@make release_header
	@make release_tab
	@make release_widget
	@make release_archiving
	@make release_icon
	@rm -rf $(WEBRA_HTDOCS)/styles/sprites/images/sprites
	svn add $(WEBRA_HTDOCS)/styles/sprites/images/*.png
	touch .sprited

############# PTZ ICON
import_file_copy_ptz:
	cp -r $(WEBRA_HTDOCS)/img/ptz/*.png ./$(input)

generator_css_ptz:
	compass compile
	@rm -rf ./images/sprites/*
	@cp -r images $(WEBRA_HTDOCS)/styles/sprites
	./parser_ptz.pl ptz

release_ptz:
	make clean_tmp
	make make_dir
	make import_file_copy_ptz 
	make generator_css_ptz 
	@cp -r ./stylesheets/sprites-ptz.css $(WEBRA_HTDOCS)/styles/sprites

############# PTZ ICON

############# TOOLBAR ICON
import_file_copy_toolbar:
	cp -r $(WEBRA_HTDOCS)/img/toolbar/icon/*.png ./$(input)

generator_css_toolbar:
	compass compile
	@rm -rf ./images/sprites/*
	@cp -r images $(WEBRA_HTDOCS)/styles/sprites
	./parser_toolbar.pl toolbar

release_toolbar:
	make clean_tmp
	make make_dir
	make import_file_copy_toolbar 
	make generator_css_toolbar 
	@cp -r ./stylesheets/sprites-toolbar.css $(WEBRA_HTDOCS)/styles/sprites
############# TOOLBAR ICON


############# TIMELINE ICON
import_file_copy_timeline:
	cp -r $(WEBRA_HTDOCS)/img/timeline/*.png ./$(input)

generator_css_timeline:
	compass compile
	@rm -rf ./images/sprites/*
	@cp -r images $(WEBRA_HTDOCS)/styles/sprites
	./parser_timeline.pl timeline

release_timeline:
	make clean_tmp
	make make_dir
	make import_file_copy_timeline 
	make generator_css_timeline 
	@cp -r ./stylesheets/sprites-timeline.css $(WEBRA_HTDOCS)/styles/sprites
############# TIMELINE ICON

############# SEARCH ICON
import_file_copy_search:
	cp -r $(WEBRA_HTDOCS)/img/search/*.png ./$(input)

generator_css_search:
	compass compile
	@rm -rf ./images/sprites/*
	@cp -r images $(WEBRA_HTDOCS)/styles/sprites
	./parser_search.pl search

release_search:
	make clean_tmp
	make make_dir
	make import_file_copy_search 
	make generator_css_search 
	@cp -r ./stylesheets/sprites-search.css $(WEBRA_HTDOCS)/styles/sprites
############# SEARCH ICON

############# HEADER ICON
import_file_copy_header:
	cp -r $(WEBRA_HTDOCS)/img/header/*.png ./$(input)

generator_css_header:
	compass compile
	@rm -rf ./images/sprites/*
	@cp -r images $(WEBRA_HTDOCS)/styles/sprites
	./parser_header.pl header

release_header:
	make clean_tmp
	make make_dir
	make import_file_copy_header 
	make generator_css_header 
	@cp -r ./stylesheets/sprites-header.css $(WEBRA_HTDOCS)/styles/sprites
############# HEADER ICON

############# TAB ICON
import_file_copy_tab:
	cp -r $(WEBRA_HTDOCS)/img/tab/*.png ./$(input)

generator_css_tab:
	compass compile
	@rm -rf ./images/sprites/*
	@cp -r images $(WEBRA_HTDOCS)/styles/sprites
	./parser_tab.pl tab

release_tab:
	make clean_tmp
	make make_dir
	make import_file_copy_tab 
	make generator_css_tab 
	@cp -r ./stylesheets/sprites-tab.css $(WEBRA_HTDOCS)/styles/sprites
############# TAB ICON

############# TAB ICON
import_file_copy_widget:
	cp -r $(WEBRA_HTDOCS)/img/widget/*.png ./$(input)

generator_css_widget:
	compass compile
	@rm -rf ./images/sprites/*
	@cp -r images $(WEBRA_HTDOCS)/styles/sprites
	./parser_widget.pl widget

release_widget:
	make clean_tmp
	make make_dir
	make import_file_copy_widget 
	make generator_css_widget 
	@cp -r ./stylesheets/sprites-widget.css $(WEBRA_HTDOCS)/styles/sprites
############# TAB ICON

############# ARCHIVING ICON
import_file_copy_archiving:
	cp -r $(WEBRA_HTDOCS)/img/archiving/*.png ./$(input)

generator_css_archiving:
	compass compile
	@rm -rf ./images/sprites/*
	@cp -r images $(WEBRA_HTDOCS)/styles/sprites
	./parser_archiving.pl archiving

release_archiving:
	make clean_tmp
	make make_dir
	make import_file_copy_archiving 
	make generator_css_archiving 
	@cp -r ./stylesheets/sprites-archiving.css $(WEBRA_HTDOCS)/styles/sprites
############# ARCHIVING ICON

############# ICON Dir ICON
import_file_copy_icon:
	cp -r $(WEBRA_HTDOCS)/img/icon/*.png ./$(input)

generator_css_icon:
	compass compile
	@rm -rf ./images/sprites/*
	@cp -r images $(WEBRA_HTDOCS)/styles/sprites
	./parser_icon.pl icon

release_icon:
	make clean_tmp
	make make_dir
	make import_file_copy_icon 
	make generator_css_icon 
	@cp -r ./stylesheets/sprites-icon.css $(WEBRA_HTDOCS)/styles/sprites
############# ICON Dir ICON


############# CLEAN TEMP
clean_tmp:
	compass clean
	rm -rf $(input)
	
clean:
	svn remove $(WEBRA_HTDOCS)/styles/sprites/images/*.png
	@rm -rf $(WEBRA_HTDOCS)/styles/sprites/images/*
	@rm -f .sprited
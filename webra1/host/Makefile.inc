
WEBRA1_HOSTDIR:=$(shell dirname $(word $(words $(MAKEFILE_LIST)), $(MAKEFILE_LIST)))

INCDIR += -I$(WEBRA1_HOSTDIR)/include

OBJS_WEBRA += $(WEBRA1_HOSTDIR)/sysman/nf_webra.o \
		$(WEBRA1_HOSTDIR)/sysman/nf_webra_app.o \
		$(WEBRA1_HOSTDIR)/sysman/nf_webra_live_app.o \
		$(WEBRA1_HOSTDIR)/sysman/nf_webra_playback_app.o \
		$(WEBRA1_HOSTDIR)/sysman/nf_webra_setup_cam_app.o \
		$(WEBRA1_HOSTDIR)/sysman/nf_webra_setup_disp_app.o \
		$(WEBRA1_HOSTDIR)/sysman/nf_webra_setup_net_app.o \
		$(WEBRA1_HOSTDIR)/sysman/nf_webra_setup_rec_app.o \
		$(WEBRA1_HOSTDIR)/sysman/nf_webra_setup_sensor_app.o \
		$(WEBRA1_HOSTDIR)/sysman/nf_webra_setup_sound_app.o \
		$(WEBRA1_HOSTDIR)/sysman/nf_webra_setup_storage_app.o \
		$(WEBRA1_HOSTDIR)/sysman/nf_webra_setup_sys_app.o \
		$(WEBRA1_HOSTDIR)/sysman/nf_webra_setup_usr_app.o \


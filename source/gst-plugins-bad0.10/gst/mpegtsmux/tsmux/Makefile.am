noinst_LTLIBRARIES = libtsmux.la
if ENABLE_SAMSUNG_WFD_SPEC
libtsmux_la_CFLAGS = $(GST_CFLAGS) $(HDCP2_CFLAGS) $(X11_CFLAGS) $(DRI2_CFLAGS) $(TBM_CFLAGS) $(XFIXES_CFLAGS) -DUSE_SAMSUNG_WFD_SPEC -DWFD_SPEC
libtsmux_la_LIBADD = $(GST_LIBS) $(HDCP2_LIBS) $(X11_LIBS) $(DRI2_LIBS) $(TBM_LIBS) $(XFIXES_LIBS)
else
libtsmux_la_CFLAGS = $(GST_CFLAGS) -DWFD_SPEC
libtsmux_la_LIBADD = $(GST_LIBS)
endif
libtsmux_la_LDFLAGS = -module -avoid-version $(X11_LDFLAGS) $(DRI2_LDFLAGS) $(DTBM_LDFLAGS) $(XFIXES_LDFLAGS)
libtsmux_la_SOURCES = tsmux.c tsmuxstream.c

if IS_QC_SPECIFIC
libtsmux_la_CFLAGS += -DENABLE_QC_SPECIFIC
endif

noinst_HEADERS = crc.h tsmuxcommon.h tsmux.h tsmuxstream.h

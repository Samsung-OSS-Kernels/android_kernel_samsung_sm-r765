Name:       gst-plugins-ext0.10
Version:    0.4.27
Summary:    GStreamer extra plugins (common)
Release:    0
VCS:        framework/multimedia/gst-plugins-ext0.10#gst-plugins-ext0.10_0.3.3-8-2-125-g8a01f7e8af22f9b5977ed9bbf6e0eff94afe837b
Group:      libs
License:    LGPLv2+
Source0:    %{name}-%{version}.tar.gz
BuildRequires:  pkgconfig(avsysaudio)
BuildRequires:  pkgconfig(camsrcjpegenc)
BuildRequires:  pkgconfig(ecore)
BuildRequires:  pkgconfig(ecore-x)
BuildRequires:  pkgconfig(evas)
BuildRequires:  pkgconfig(mm-ta)
#BuildRequires:  pkgconfig(drm-client)
BuildRequires:  pkgconfig(gstreamer-plugins-base-0.10)
BuildRequires:  pkgconfig(gstreamer-0.10)  
BuildRequires:  pkgconfig(libexif)
BuildRequires:  pkgconfig(libxml-2.0)
BuildRequires:	pkgconfig(libdri2)
BuildRequires:	pkgconfig(x11)
BuildRequires:	pkgconfig(xext)
BuildRequires:	pkgconfig(xv)
BuildRequires:	pkgconfig(xdamage)
BuildRequires:  pkgconfig(libtbm)
BuildRequires:  pkgconfig(libdrm)
BuildRequires:	pkgconfig(dri2proto)
BuildRequires:	pkgconfig(xfixes)
BuildRequires:  sec-product-features

%description
GStreamer extra plugins (common)

%prep
%setup -q


%build
%if 0%{?sec_build_binary_debug_enable}
export CFLAGS="$CFLAGS -DTIZEN_DEBUG_ENABLE"
export CXXFLAGS="$CXXFLAGS –DTIZEN_DEBUG_ENABLE"
export FFLAGS="$FFLAGS -DTIZEN_DEBUG_ENABLE"
%endif
export CFLAGS+=" -DCONTROL_PAGECACHE -DGST_EXT_TIME_ANALYSIS -DEXPORT_API=\"__attribute__((visibility(\\\"default\\\")))\" "

./autogen.sh --disable-static
# append the '--define "sec_product_feature_mmfw_codec_qc 1"' to gbs compilation command to enable QC MSM specific changes. While building for target SCM will automatically take care of it
%configure  --disable-static \
 --disable-ext-evasimagesink\
 --disable-ext-xvimagesrc\
 --disable-ext-gstreamer-camera\
 --disable-ext-audiotp\
 --disable-ext-audioeq\
 --disable-ext-dashdemux\
%if 0%{?sec_product_feature_mmfw_codec_qc}
 --enable-qc-specific
%endif

make %{?jobs:-j%jobs}

%install
rm -rf %{buildroot}
mkdir -p %{buildroot}/usr/share/license
cp COPYING %{buildroot}/usr/share/license/%{name}
%make_install


%files
%manifest gst-plugins-ext0.10.manifest
%defattr(-,root,root,-)  
%{_libdir}/gstreamer-0.10/*.so
/usr/share/license/%{name}

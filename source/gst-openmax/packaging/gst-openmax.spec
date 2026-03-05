
Name:       gst-openmax
Summary:    GStreamer plug-in that allows communication with OpenMAX IL components
Version:    0.10.2
Release:    11
Group:      TO_BE/FILLED_IN
License:    LGPLv2.1
Source0:    %{name}-%{version}.tar.gz
BuildRequires: which
BuildRequires: pkgconfig(gstreamer-0.10)
BuildRequires: pkgconfig(gstreamer-plugins-base-0.10)
BuildRequires: pkgconfig(iniparser)
BuildRequires: pkgconfig(libdrm)

BuildRequires:  pkgconfig(x11)
BuildRequires:  pkgconfig(libtbm)
BuildRequires:  pkgconfig(libdri2)
BuildRequires:  pkgconfig(xfixes)
BuildRequires:  sec-product-features

%description
gst-openmax is a GStreamer plug-in that allows communication with OpenMAX IL components.
Multiple OpenMAX IL implementations can be used.

%prep
%setup -q

%build
./autogen.sh --noconfigure
CFLAGS="$CFLAGS -Wno-unused-but-set-variable -Wno-unused-local-typedefs" %configure --disable-static --prefix=%{_prefix}\
%if 0%{?sec_product_feature_mmfw_codec_qc}
  --enable-msm8974 \
%endif
%if "%{sec_product_feature_system_chipset_name}" == "exynos7270"
  --enable-exynos7270 \
%endif
%if 0%{?sec_build_binary_debug_enable}
export CFLAGS="$CFLAGS -DTIZEN_DEBUG_ENABLE"
export CXXFLAGS="$CXXFLAGS -DTIZEN_DEBUG_ENABLE"
export FFLAGS="$FFLAGS -DTIZEN_DEBUG_ENABLE"
%endif

make %{?jobs:-j%jobs}


%install
rm -rf %{buildroot}
mkdir -p %{buildroot}/usr/share/license
cp COPYING %{buildroot}/usr/share/license/%{name}
%make_install

%files
%manifest gst-openmax.manifest
%defattr(-,root,root,-)
%{_libdir}/gstreamer-0.10/libgstomx.so
/usr/share/license/%{name}


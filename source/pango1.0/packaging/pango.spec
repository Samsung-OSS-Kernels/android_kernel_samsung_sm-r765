%define freetype_version 2.1.3-3
%define fontconfig_version 2.6
%define cairo_version 1.7.6

Name:       pango
Summary:    System for layout and rendering of internationalized text
Version:    1.31.0
Release:    2
Group:      System/Libraries
License:    LGPLv2+
URL:        http://www.pango.org
Source0:    http://download.gnome.org/sources/pango/1.26/pango-%{version}.tar.gz
Source1001: packaging/pango.manifest
Patch0: 01_modules.patch
BuildRequires:  pkgconfig(glib-2.0)
BuildRequires:  pkgconfig(freetype2) >= %{freetype_version}
BuildRequires:  pkgconfig(fontconfig) >= %{fontconfig_version}
BuildRequires:  pkgconfig(xt)
BuildRequires:  pkgconfig(xft)
BuildRequires:  pkgconfig(xrender)
BuildRequires:  pkgconfig(x11)
BuildRequires:  pkgconfig(xext)
BuildRequires:  pkgconfig(cairo) >= %{cairo_version}
BuildRequires:  pkgconfig(harfbuzz)
BuildRequires:  which
BuildRequires:  autoconf

%description
Pango is a library for laying out and rendering of text, with an emphasis
on internationalization. Pango can be used anywhere that text layout is needed,
though most of the work on Pango so far has been done in the context of the
GTK+ widget toolkit. Pango forms the core of text and font handling for GTK+.

Pango is designed to be modular; the core Pango layout engine can be used
with different font backends.

The integration of Pango with Cairo provides a complete solution with high
quality text handling and graphics rendering.

%package    devel
Summary:    Development files for pango
Group:      Development/Libraries
Requires:   %{name} = %{version}-%{release}

%description devel
The pango-devel package includes the header files and developer documentation
for the pango package.

%define MODVER 1.8.0

%prep
%setup -q
%patch0 -p1

%build
cp %{SOURCE1001} .
./autogen.sh
%configure --disable-static \
        --sysconfdir=/etc \
        --with-x \
        --enable-freetype \
        --disable-glibtest \
        --enable-explicit-deps=yes \
        --enable-gtk-doc=no \
	--enable-man=no \
	--disable-doc-cross-references \
        --disable-xft \
        ac_cv_lib_cairo_cairo_xlib_surface_create=yes \
        ac_cv_lib_cairo_cairo_ft_scaled_font_lock_face=yes

make %{?jobs:-j%jobs}

%install
rm -rf %{buildroot}
%make_install
rm -rf $RPM_BUILD_ROOT/usr/share/gtk-doc
rm -rf $RPM_BUILD_ROOT/usr/share/man
mkdir -p %{buildroot}/usr/share/license
cp COPYING %{buildroot}/usr/share/license/%{name}

mkdir -p %{buildroot}%{_libdir}/pango/%{MODVER}/module-files.d
touch $RPM_BUILD_ROOT%{_libdir}/pango/%{MODVER}/module-files.d/%{name}.modules

%post
/sbin/ldconfig
%{_bindir}/pango-querymodules > %{_libdir}/pango/%{MODVER}/module-files.d/%{name}.modules

%postun -p /sbin/ldconfig

%files
%manifest pango.manifest
%{_libdir}/libpango*-*.so.*
%{_libdir}/pango
%{_bindir}/pango-querymodules
/usr/share/license/%{name}

%files devel
%manifest pango.manifest
%{_libdir}/libpango*.so
%{_includedir}/*
%{_libdir}/pkgconfig/*.pc
%{_bindir}/pango-view
#%dir %{_sysconfdir}/pango
#%config %{_sysconfdir}/pango/pangox.aliases

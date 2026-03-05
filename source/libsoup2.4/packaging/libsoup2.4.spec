Name:       libsoup2.4
Summary:    HTTP client/server library for GNOME
Version:    2.38.1_0.4.30
Release:    1
VCS:        magnolia/framework/connectivity/libsoup2.4#submit/master/20130118.054907-208-ga9f6ec5adb0bda7c677f5aeb8008786e864392f1
Group:      Applications/Networking
License:    LGPLv2
URL:        http://live.gnome.org/LibSoup
Source0:    %{name}-%{version}.tar.gz

BuildRequires:  pkgconfig(glib-2.0)
BuildRequires:  pkgconfig(gnutls)
BuildRequires:  pkgconfig(sqlite3)
BuildRequires:  pkgconfig(libxml-2.0)
BuildRequires:  pkgconfig(zlib)
BuildRequires:  glib-networking
BuildRequires:  pkgconfig(dlog)
BuildRequires:  pkgconfig(spindly)
Requires(post): /sbin/ldconfig
Requires(postun): /sbin/ldconfig


%description
an HTTP library implementation in C (shared libs)



%package devel
Summary:    an HTTP library implementation in C (development files)
Group:      Applications/Networking
Requires:   %{name} = %{version}-%{release}

%description devel
an HTTP library implementation in C (development files).

%prep
%setup -q -n %{name}-%{version}

%build

touch gtk-doc.make
./configure --prefix=/usr \
%if 0%{?tizen_build_binary_release_type_eng}
	--enable-tizen-engineer-mode \
%endif
	--enable-tizen-spdy \
	--disable-static --without-gnome --enable-sqllite=yes --disable-tls-check

make V=1 %{?jobs:-j%jobs}

%install
rm -rf %{buildroot}
mkdir -p %{buildroot}/usr/share/license
cp COPYING %{buildroot}/usr/share/license/%{name}

%make_install

%post -p /sbin/ldconfig

%postun -p /sbin/ldconfig


%files
%manifest libsoup2.4.manifest
/usr/share/license/%{name}
/usr/lib/*.so.*

%files devel
/usr/include/libsoup-2.4/*
/usr/lib/*.so
/usr/lib/pkgconfig/libsoup-2.4.pc


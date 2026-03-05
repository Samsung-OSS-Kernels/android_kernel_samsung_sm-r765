# Combined gcc / cross-armv*-gcc(-accel) specfile
%ifarch x86_64
%define x64 x64
%endif
#define gcc_package_version 46
Name: cross-armv7nhl-gcc-accel-%{!?x64:x86}%{?x64}

# crossbuild / accelerator section
# \/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/
%define crossbuild 0
%define accelerator_crossbuild 0
%if "%{name}" != "gcc%{?gcc_package_version}"
# this is the ix86 -> arm cross compiler (cross-armv*-gcc%{?gcc_package_version})
#
# cross arch retrieval
%define crossarch %{lua: x=string.gsub(rpm.expand("%{name}"), "cross%-(.*)%-"..rpm.expand("gcc%{?gcc_package_version}"), "%1"); print(x)}
# We set requires/provides by hand and disable post-build-checks.
# Captain Trunk: Sledge, you cannot disarm that nuclear bomb!
# Sledge Hammer: Trust me, I know what I'm doing.
AutoReqProv: 0
AutoReq: false
#!BuildIgnore: rpmlint-Moblin rpmlint-mini post-build-checks
# cross platform
%define cross_gcc_target_platform %{crossarch}-tizen-linux-gnueabi
# gcc_target_platform holds the host (executing the compiler)
# cross_gcc_target_platform holds the target (for which the compiler is producing binaries)
# prefix for cross compiler
%define _prefix /opt/cross
# strip of 'foreign arch' symbols fails
%define __strip /bin/true
# sysroot for cross-compiler
%define crosssysroot %{_prefix}/%{cross_gcc_target_platform}/sys-root
# flag
%define crossbuild 1
# macros in buildrequires is hard to expand for the scheduler (e.g. crossarch) which would make this easier.
#BuildRequires: cross-%{crossarch}-eglibc cross-%{crossarch}-glibc-devel cross-%{crossarch}-glibc-headers
#BuildRequires: cross-%{crossarch}-kernel-headers cross-%{crossarch}-binutils
# Fixme: find way to make this without listing every package
%if "%{name}" == "cross-armv5tel-gcc%{?gcc_package_version}"
BuildRequires: cross-armv5tel-eglibc cross-armv5tel-eglibc-devel cross-armv5tel-eglibc-headers
BuildRequires: cross-armv5tel-kernel-headers cross-armv5tel-binutils
%define crossextraconfig %{nil}
%endif
%if "%{name}" == "cross-armv6l-gcc%{?gcc_package_version}"
BuildRequires: cross-armv6l-eglibc cross-armv6l-eglibc-devel cross-armv6l-eglibc-headers
BuildRequires: cross-armv6l-kernel-headers cross-armv6l-binutils
%define crossextraconfig %{nil}
%endif
%if "%{name}" == "cross-armv7l-gcc%{?gcc_package_version}"
BuildRequires: cross-armv7l-eglibc cross-armv7l-eglibc-devel cross-armv7l-eglibc-headers
BuildRequires: cross-armv7l-kernel-headers cross-armv7l-binutils
%define crossextraconfig --with-float=softfp --with-fpu=vfpv3 --with-arch=armv7-a
%endif
%if "%{name}" == "cross-armv7hl-gcc%{?gcc_package_version}"
BuildRequires: cross-armv7hl-eglibc cross-armv7hl-eglibc-devel cross-armv7hl-eglibc-headers
BuildRequires: cross-armv7hl-kernel-headers cross-armv7hl-binutils
%define crossextraconfig --with-float=hard --with-fpu=vfpv3-d16 --with-arch=armv7-a
%endif
%if "%{name}" == "cross-armv7nhl-gcc%{?gcc_package_version}"
BuildRequires: cross-armv7nhl-eglibc cross-armv7nhl-eglibc-devel cross-armv7nhl-eglibc-headers
BuildRequires: cross-armv7nhl-kernel-headers cross-armv7nhl-binutils
%define crossextraconfig --with-float=hard --with-fpu=neon --with-arch=armv7-a
%endif
# Fixme: see above
%if "%{name}" == "cross-armv5tel-gcc%{?gcc_package_version}-accel-x86" || "%{name}" == "cross-armv5tel-gcc%{?gcc_package_version}-accel-x64"
BuildRequires: cross-armv5tel-eglibc cross-armv5tel-eglibc-devel cross-armv5tel-eglibc-headers
BuildRequires: cross-armv5tel-kernel-headers cross-armv5tel-binutils
%define crossextraconfig %{nil}
%endif
%if "%{name}" == "cross-armv6l-gcc%{?gcc_package_version}-accel-x86" || "%{name}" == "cross-armv6l-gcc%{?gcc_package_version}-accel-x64"
BuildRequires: cross-armv6l-eglibc cross-armv6l-eglibc-devel cross-armv6l-eglibc-headers
BuildRequires: cross-armv6l-kernel-headers cross-armv6l-binutils
%define crossextraconfig %{nil}
%endif
%if "%{name}" == "cross-armv7l-gcc%{?gcc_package_version}-accel-x86" || "%{name}" == "cross-armv7l-gcc%{?gcc_package_version}-accel-x64"
BuildRequires: cross-armv7l-eglibc cross-armv7l-eglibc-devel cross-armv7l-eglibc-headers
BuildRequires: cross-armv7l-kernel-headers cross-armv7l-binutils
%define crossextraconfig --with-float=softfp --with-fpu=vfpv3 --with-arch=armv7-a
%endif
%if "%{name}" == "cross-armv7hl-gcc%{?gcc_package_version}-accel-x86" || "%{name}" == "cross-armv7hl-gcc%{?gcc_package_version}-accel-x64"
BuildRequires: cross-armv7hl-eglibc cross-armv7hl-eglibc-devel cross-armv7hl-eglibc-headers
BuildRequires: cross-armv7hl-kernel-headers cross-armv7hl-binutils
%define crossextraconfig --with-float=hard --with-fpu=vfpv3-d16 --with-arch=armv7-a
%endif
%if "%{name}" == "cross-armv7nhl-gcc%{?gcc_package_version}-accel-x86" || "%{name}" == "cross-armv7nhl-gcc%{?gcc_package_version}-accel-x64"
BuildRequires: cross-armv7nhl-eglibc cross-armv7nhl-eglibc-devel cross-armv7nhl-eglibc-headers
BuildRequires: cross-armv7nhl-kernel-headers cross-armv7nhl-binutils
%define crossextraconfig --with-float=hard --with-fpu=neon --with-arch=armv7-a
%endif
# single target atm.
ExclusiveArch: %ix86 x86_64
#
# special handling for Tizen ARM build acceleration
# cross-armv*-gcc%{?gcc_package_version}-accel
%if "%{lua: x=string.gsub(rpm.expand("%{name}"), "cross%-.*%-"..rpm.expand("gcc%{?gcc_package_version}").."%-(accel)%-?.*", "%1"); print(x)}" == "accel"
# cross architecture
%define crossarch %{lua: x=string.gsub(rpm.expand("%{name}"), "cross%-(.*)%-"..rpm.expand("gcc%{?gcc_package_version}").."%-accel%-?.*", "%1"); print(x)}
# cross target platform
%define cross_gcc_target_platform %{crossarch}-tizen-linux-gnueabi
# prefix - as it's going to "replace" the original compiler ...
%define _prefix /usr
# cross-build sets sysroot as default , we need to override this a bit
%define crosssysroot //
# where to find the libs during the build
%define crossbuildsysroot /opt/cross/%{cross_gcc_target_platform}/sys-root
# flags
%define crossbuild 1
%define accelerator_crossbuild 1
# where to find the libs at runtime
%define newrpath /emul/ia32-linux/%{_lib}:/emul/ia32-linux/usr/%{_lib}
%define _build_name_fmt    %%{ARCH}/%%{NAME}-%%{VERSION}-%%{RELEASE}.%%{ARCH}.dontuse.rpm
%endif
# end special accel
%endif
# /\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\
# end crossbuild / accelerator section

%global gcc_version 4.6.4
%global gcc_release 2013.05
%global gcc_dir_version %{lua: x=string.gsub(rpm.expand("%gcc_version"), "(%d*%.%d*).*", "%1"); print(x)}
%if 0%{?gcc_package_version}
%global binsuffix -%gcc_dir_version
%else$
%global gcc_old_package_version %{lua: x=string.gsub(rpm.expand("%gcc_dir_version"), "%.", ""); print(x)}
%endif
%global release_prefix %{gcc_release}
#global _unpackaged_files_terminate_build 0
%ifarch %{arm}
%global build_cloog 0
%else
%if %{crossbuild}
%global build_cloog 0
%else
%global build_cloog 0
%endif
%endif
#global multilib_64_archs x86_64
%ifarch x86_64
%global multilib_32_arch i686
%endif

Summary: Various compilers (C, C++, Objective-C, Java, ...)
Version: %{gcc_version}
Release: %{gcc_release}
License: GPLv3+, GPLv3+ with exceptions and GPLv2+ with exceptions
Group: Development/Languages
URL: http://gcc.gnu.org
Source0: gcc-linaro-%{gcc_dir_version}-%{gcc_release}.tar.bz2
Source1: libgcc_post_upgrade.c
Source10: gmp-4.3.2.tar.bz2
Source11: mpfr-2.4.2.tar.bz2
Source12: mpc-0.8.1.tar.gz
Source100: gcc-rpmlintrc
Source200: baselibs.conf
Source300: precheckin.sh
Source301: aaa_README.PACKAGER
Source1001: gcc.manifest
Patch41: libgcc_post_upgrade.c.arm.patch
Patch1000: gcc_arm_hard_float_dynamic_linker_revert.patch

BuildRequires: binutils >= 2.19.51.0.14
BuildRequires: eglibc-devel >= 2.4.90-13
BuildRequires: eglibc-static
BuildRequires: zlib-devel
BuildRequires: bison
BuildRequires: flex
BuildRequires: elfutils-devel >= 0.72
%if %{build_cloog}
BuildRequires: ppl >= 0.10, ppl-devel >= 0.10, cloog-ppl >= 0.15, cloog-ppl-devel >= 0.15
%endif

Requires: cpp%{?gcc_package_version} = %{version}-%{release}
Requires: libgcc >= %{version}-%{release}
Requires: libgomp >= %{version}-%{release}
Requires: libmudflap >= %{version}-%{release}
Requires: eglibc-devel
Requires: binutils >= 2.19.51.0.14

%if !%{crossbuild}
Obsoletes: gcc%{?gcc_package_version} < %{version}-%{release}
%if 0%{?gcc_old_package_version}
Obsoletes: gcc%{?gcc_old_package_version}
%endif
AutoReq: true
# /!crossbuild
%endif

#We need -gnueabi indicator for ARM
%ifnarch %{arm}
%global _gnu %{nil}
%endif
%global gcc_target_platform %{_target_platform}

%description
The gcc package contains the GNU Compiler Collection version %{version}.
You'll need this package in order to compile C code.

%package -n cpp%{?gcc_package_version}
Summary: The C Preprocessor
Group: Development/Languages
Obsoletes: cpp%{?gcc_package_version} < %{version}-%{release}
%if 0%{?gcc_old_package_version}
Obsoletes: cpp%{?gcc_old_package_version}
%endif
AutoReq: true

%description -n cpp%{?gcc_package_version}
Cpp is the GNU C-Compatible Compiler Preprocessor.
Cpp is a macro processor which is used automatically
by the C compiler to transform your program before actual
compilation. It is called a macro processor because it allows
you to define macros, abbreviations for longer
constructs.

The C preprocessor provides four separate functionalities: the
inclusion of header files (files of declarations that can be
substituted into your program); macro expansion (you can define macros,
and the C preprocessor will replace the macros with their definitions
throughout the program); conditional compilation (using special
preprocessing directives, you can include or exclude parts of the
program according to various conditions); and line control (if you use
a program to combine or rearrange source files into an intermediate
file which is then compiled, you can use line control to inform the
compiler about where each source line originated).

You should install this package if you are a C programmer and you use
macros.

%package locale
Summary: GCC version %{version} locale files
Group: System Environment/Libraries
Obsoletes: gcc%{?gcc_package_version}-locale < %{version}-%{release}
%if 0%{?gcc_old_package_version}
Obsoletes: gcc%{?gcc_old_package_version}-locale
%endif
AutoReq: false

%description locale
This package contains localization files for GCC.

%package -n libgcc%{?gcc_package_version}
Summary: GCC version %{version} shared support library
Group: System Environment/Libraries
Provides: libgcc = %{version}-%{release}
Obsoletes: libgcc%{?gcc_package_version} < %{version}-%{release}
%if 0%{?gcc_old_package_version}
Obsoletes: libgcc%{?gcc_old_package_version}
%endif
AutoReq: false

%description -n libgcc%{?gcc_package_version}
This package contains GCC shared support library which is needed
e.g. for exception handling support.

%package c++
Summary: C++ support for GCC
Group: Development/Languages
Requires: gcc%{?gcc_package_version} = %{version}-%{release}
Requires: libstdc++%{?gcc_package_version}-devel = %{version}-%{release}
Obsoletes: gcc%{?gcc_package_version}-c++ < %{version}-%{release}
%if 0%{?gcc_old_package_version}
Obsoletes: gcc%{?gcc_old_package_version}-c++
%endif
AutoReq: true

%description c++
This package adds C++ support to the GNU Compiler Collection.
It includes support for most of the current C++ specification,
including templates and exception handling.

%package -n libstdc++%{?gcc_package_version}
Summary: GNU Standard C++ Library
Group: System Environment/Libraries
Provides: libstdc++ = %{version}-%{release}
Obsoletes: libstdc++%{?gcc_package_version} < %{version}-%{release}
%if 0%{?gcc_old_package_version}
Obsoletes: libstdc++%{?gcc_old_package_version}
%endif
AutoReq: true
Requires: eglibc

%description -n libstdc++%{?gcc_package_version}
The libstdc++ package contains a rewritten standard compliant GCC Standard
C++ Library.

%package -n libstdc++%{?gcc_package_version}-devel
Summary: Header files and libraries for C++ development
Group: Development/Libraries
Requires: eglibc-devel
Requires: libstdc++ >= %{version}-%{release}
Obsoletes: libstdc++%{?gcc_package_version}-devel < %{version}-%{release}
%if 0%{?gcc_old_package_version}
Obsoletes: libstdc++%{?gcc_old_package_version}-devel
%endif
AutoReq: true

%description -n libstdc++%{?gcc_package_version}-devel
This is the GNU implementation of the standard C++ libraries.  This
package includes the header files and libraries needed for C++
development. This includes rewritten implementation of STL.

%package -n libstdc++%{?gcc_package_version}-docs
Summary: Documentation for the GNU standard C++ library
Group: Development/Libraries
Obsoletes: libstdc++%{?gcc_package_version}-docs < %{version}-%{release}
%if 0%{?gcc_old_package_version}
Obsoletes: libstdc++%{?gcc_old_package_version}-docs
%endif
AutoReq: true

%description -n libstdc++%{?gcc_package_version}-docs
Manual, doxygen generated API information and Frequently Asked Questions
for the GNU standard C++ library.

%package -n libgomp%{?gcc_package_version}
Summary: GCC OpenMP v3.0 shared support library
Group: System Environment/Libraries
Provides: libgomp = %{version}-%{release}
Obsoletes: libgomp%{?gcc_old_package_version} < %{version}-%{release}
%if 0%{?gcc_old_package_version}
Obsoletes: libgomp%{?gcc_old_package_version}
%endif

%description -n libgomp%{?gcc_package_version}
This package contains GCC shared support library which is needed
for OpenMP v3.0 support.

%package -n libmudflap%{?gcc_package_version}
Summary: GCC mudflap shared support library
Group: System Environment/Libraries
Provides: libmudflap = %{version}-%{release}
Obsoletes: libmudflap%{?gcc_old_package_version} < %{version}-%{release}
%if 0%{?gcc_old_package_version}
Obsoletes: libmudflap%{?gcc_old_package_version}
%endif

%description -n libmudflap%{?gcc_package_version}
This package contains GCC shared support library which is needed
for mudflap support.

%package -n gcc%{?gcc_package_version}-multilib
Summary: for 64bit multilib support
Group: System Environment/Libraries
AutoReq: true

%description -n gcc%{?gcc_package_version}-multilib
This is one set of libraries which support 64bit multilib on top of
32bit enviroment from compiler side.

%prep
%setup -q -n gcc-linaro-%{gcc_dir_version}-%{gcc_release}
%patch1000 -p1

tar xf %{SOURCE10}
ln -sf gmp-4.3.2 gmp
tar xf %{SOURCE11}
ln -sf mpfr-2.4.2 mpfr
tar xf %{SOURCE12}
ln -sf mpc-0.8.1 mpc

cp %{SOURCE1001} .

echo %{gcc_version} > gcc/FULL-VER
cat gcc/FULL-VER | cut -d '.' -f 1-2 > gcc/BASE-VER

cp -a libstdc++-v3/config/cpu/i{4,3}86/atomicity.h

./contrib/gcc_update --touch

LC_ALL=C sed -i -e 's/\xa0/ /' gcc/doc/options.texi

%build
rm -fr obj-%{gcc_target_platform}
mkdir obj-%{gcc_target_platform}
cd obj-%{gcc_target_platform}


CC=gcc
OPT_FLAGS=`echo %{optflags}|sed -e 's/\(-Wp,\)\?-D_FORTIFY_SOURCE=[12]//g'`
OPT_FLAGS=`echo $OPT_FLAGS|sed -e 's/-m64//g;s/-m32//g;s/-m31//g'`
%ifarch %{ix86}
OPT_FLAGS=`echo $OPT_FLAGS|sed -e 's/-march=i.86//g'`
%endif
OPT_FLAGS=`echo "$OPT_FLAGS" | sed -e 's/[[:blank:]]\+/ /g'`
case "$OPT_FLAGS" in
  *-fasynchronous-unwind-tables*)
    sed -i -e 's/-fno-exceptions /-fno-exceptions -fno-asynchronous-unwind-tables/' \
      ../gcc/Makefile.in
    ;;
esac

%ifarch %arm
# gcc 45 segfaults on O2g.gch generation. (cc1plus)
%define ARM_EXTRA_CONFIGURE --enable-libstdcxx-pch
# for armv7hl reset the gcc specs
%ifarch armv6l
%define ARM_EXTRA_CONFIGURE --enable-libstdcxx-pch --with-fpu=vfp --with-arch=armv6
%endif
%ifarch armv7l armv7el
%define ARM_EXTRA_CONFIGURE --enable-libstdcxx-pch --with-fpu=vfpv3-d16 --with-arch=armv7-a
%endif
%ifarch armv7hl armv8el
%define ARM_EXTRA_CONFIGURE --enable-libstdcxx-pch --with-float=hard --with-fpu=vfpv3-d16 --with-arch=armv7-a
%endif
# for armv7nhl reset the gcc specs
%ifarch armv7nhl
%define ARM_EXTRA_CONFIGURE --enable-libstdcxx-pch --with-float=hard --with-fpu=neon --with-arch=armv7-a
%endif
%endif

%if %{crossbuild}
# cross build
export PATH=/opt/cross/bin:$PATH
# strip all after -march . no arch specific options in cross-compiler build .
# -march=core2 -mssse3 -mtune=atom -mfpmath=sse -fasynchronous-unwi
export OPT_FLAGS=`echo "$OPT_FLAGS" | sed -e "s#\-march=.*##g"`
export OPT_FLAGS=`echo "$OPT_FLAGS" | sed -e "s#\-mtune=.*##g"`
%if %{accelerator_crossbuild}
# adding -rpath to the special crosscompiler
export OPT_FLAGS="$OPT_FLAGS -Wl,-rpath,/emul/ia32-linux/usr/%{_lib}:/emul/ia32-linux/%{_lib}:/usr/%{_lib}:/%{_lib}:/usr/lib:/lib"
%endif
%endif

CC="$CC" CFLAGS="$OPT_FLAGS" CXXFLAGS="`echo $OPT_FLAGS | sed 's/ -Wall / /g'`" XCFLAGS="$OPT_FLAGS" TCFLAGS="$OPT_FLAGS" \
	../configure --prefix=%{_prefix} --mandir=%{_mandir} --infodir=%{_infodir} --libexecdir=%{_libexecdir} \
	--enable-shared --enable-linker-build-id \
%if 0%{?gcc_package_version}
	--program-suffix=%{binsuffix} \
%endif
%ifarch %{arm}
	--enable-checking=release \
	--disable-sjlj-exceptions \
	%ARM_EXTRA_CONFIGURE \
%else
%if %{crossbuild}
	--build=%{gcc_target_platform} \
	--host=%{gcc_target_platform} \
	--target=%{cross_gcc_target_platform} \
	--disable-checking \
%else
	--enable-checking=release \
	--enable-multiarch \
%endif
%endif
	--disable-multilib \
%if %{build_cloog}
	--with-ppl --with-cloog \
	--disable-ppl-version-check \
	--enable-cloog-backend=ppl \
%endif
	--with-system-zlib --enable-__cxa_atexit --disable-libunwind-exceptions \
	--enable-gnu-unique-object --enable-lto \
	--without-included-gettext \
	--enable-threads=posix \
	--enable-nls \
	--disable-bootstrap \
	--enable-clocale=gnu --enable-libstdcxx-time=yes \
	--enable-plugin --enable-gold --enable-ld=default --with-plugin-ld=ld.gold \
	--enable-languages=c,c++ \
	--disable-libgcj \
	--disable-libquadmath \
%if !%{crossbuild}
%ifarch %{ix86} x86_64
	--with-tune=generic \
%endif
%ifarch %{ix86}
	--with-arch=i686 \
%endif
%ifarch x86_64
	--with-arch_32=i686 \
%endif
	--build=%{gcc_target_platform}  || ( cat config.log ; exit 1 )
#end for x86
%else
%if !%{accelerator_crossbuild}
	%{crossextraconfig} \
	--with-sysroot=%{crosssysroot}
#end for cross-compiler
%else
	%{crossextraconfig} \
	--program-transform-name='s/%{cross_gcc_target_platform}-//' \
	--with-gxx-include-dir=%{_prefix}/include/c++/%{gcc_dir_version} \
	--with-build-sysroot=%{crossbuildsysroot} \
	--with-sysroot=%{crosssysroot}
#end for special cross-compiler
%endif
%endif

make %{?_smp_mflags} BOOT_CFLAGS="$OPT_FLAGS"


# Make generated man pages even if Pod::Man is not new enough
perl -pi -e 's/head3/head2/' ../contrib/texi2pod.pl
for i in ../gcc/doc/*.texi; do
  cp -a $i $i.orig; sed 's/ftable/table/' $i.orig > $i
done
make -C gcc generated-manpages
for i in ../gcc/doc/*.texi; do mv -f $i.orig $i; done
cd ..


%install
rm -fr %{buildroot}

cd obj-%{gcc_target_platform}

%if !%{crossbuild}
# native
TARGET_PLATFORM=%{gcc_target_platform}
# There are some MP bugs in libstdc++ Makefiles
make -C %{gcc_target_platform}/libstdc++-v3
%else
# cross build
export PATH=/opt/cross/bin:$PATH
# strip all after -march . no arch specific options in cross-compiler build .
# -march=core2 -mssse3 -mtune=atom -mfpmath=sse -fasynchronous-unwi
export OPT_FLAGS=`echo "$OPT_FLAGS" | sed -e "s#\-march=.*##g"`
#echo "$OPT_FLAGS"
#TARGET_PLATFORM=%{cross_gcc_target_platform}
# There are some MP bugs in libstdc++ Makefiles
#make -C %{cross_gcc_target_platform}/libstdc++-v3
%endif

make DESTDIR=%{buildroot} install
#prefix=%{buildroot}%{_prefix} mandir=%{buildroot}%{_mandir} \
#  infodir=%{buildroot}%{_infodir} install

%if !%{crossbuild}
# native
# \/\/\/

FULLPATH=%{buildroot}%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}
FULLEPATH=%{buildroot}%{_libexecdir}/gcc/%{gcc_target_platform}/%{gcc_dir_version}

ln -sf gcc%{?binsuffix} %{buildroot}%{_prefix}/bin/cc%{?binsuffix}
mkdir -p %{buildroot}/lib
ln -sf ..%{_prefix}/bin/cpp%{?binsuffix} %{buildroot}/lib/cpp%{?binsuffix}
rm -f %{buildroot}%{_infodir}/dir
gzip -9 %{buildroot}%{_infodir}/*.info*
rm -rf %{buildroot}%{_mandir}/man7

cxxconfig="`find %{gcc_target_platform}/libstdc++-v3/include -name c++config.h`"
for i in `find %{gcc_target_platform}/[36]*/libstdc++-v3/include -name c++config.h 2>/dev/null`; do
  if ! diff -up $cxxconfig $i; then
    cat > %{buildroot}%{_prefix}/include/c++/%{gcc_dir_version}/%{gcc_target_platform}/bits/c++config.h <<EOF
#ifndef _CPP_CPPCONFIG_WRAPPER
#define _CPP_CPPCONFIG_WRAPPER 1
#include <bits/wordsize.h>
#if __WORDSIZE == 32
%ifarch %{multilib_64_archs}
`cat $(find %{gcc_target_platform}/32/libstdc++-v3/include -name c++config.h)`
%else
`cat $(find %{gcc_target_platform}/libstdc++-v3/include -name c++config.h)`
%endif
#else
%ifarch %{multilib_64_archs}
`cat $(find %{gcc_target_platform}/libstdc++-v3/include -name c++config.h)`
%else
`cat $(find %{gcc_target_platform}/64/libstdc++-v3/include -name c++config.h)`
%endif
#endif
#endif
EOF
    break
  fi
done

for f in `find %{buildroot}%{_prefix}/include/c++/%{gcc_dir_version}/%{gcc_target_platform}/ -name c++config.h`; do
  for i in 1 2 4 8; do
    sed -i -e 's/#define _GLIBCXX_ATOMIC_BUILTINS_'$i' 1/#ifdef __GCC_HAVE_SYNC_COMPARE_AND_SWAP_'$i'\
&\
#endif/' $f
  done
done

# Nuke bits/stdc++.h.gch dirs
# 1) there is no bits/stdc++.h header installed, so when gch file can't be
#    used, compilation fails
# 2) sometimes it is hard to match the exact options used for building
#    libstdc++-v3 or they aren't desirable
# 3) there are multilib issues, conflicts etc. with this
# 4) it is huge
# People can always precompile on their own whatever they want, but
# shipping this for everybody is unnecessary.
rm -rf %{buildroot}%{_prefix}/include/c++/%{gcc_dir_version}/%{gcc_target_platform}/bits/stdc++.h.gch


if [ -n "$FULLLPATH" ]; then
  mkdir -p $FULLLPATH
else
  FULLLPATH=$FULLPATH
fi

find %{buildroot} -name \*.la | xargs rm -f

mkdir -p %{buildroot}/%{_lib}
mv -f %{buildroot}%{_prefix}/%{_lib}/libgcc_s.so.1 %{buildroot}/%{_lib}/libgcc_s-%{gcc_dir_version}.so.1
chmod 755 %{buildroot}/%{_lib}/libgcc_s-%{gcc_dir_version}.so.1
ln -sf libgcc_s-%{gcc_dir_version}.so.1 %{buildroot}/%{_lib}/libgcc_s.so.1
ln -sf /%{_lib}/libgcc_s.so.1 %{buildroot}/%{_libdir}/libgcc_s.so
ln -sf /%{_lib}/libgcc_s.so.1 $FULLPATH/libgcc_s.so
%ifarch %{multilib_64_archs}
ln -sf /lib/libgcc_s.so.1 $FULLPATH/32/libgcc_s.so
%endif

mkdir -p %{buildroot}%{_libexecdir}/getconf
if gcc/xgcc -B gcc/ -E -dD -xc /dev/null | grep __LONG_MAX__.*2147483647; then
  ln -sf POSIX_V6_ILP32_OFF32 %{buildroot}%{_libexecdir}/getconf/default
else
  ln -sf POSIX_V6_LP64_OFF64 %{buildroot}%{_libexecdir}/getconf/default
fi


mkdir -p %{buildroot}%{_datadir}/gdb/auto-load/%{_prefix}/%{_lib}
mv -f %{buildroot}%{_prefix}/%{_lib}/libstdc++*gdb.py* \
      %{buildroot}%{_datadir}/gdb/auto-load/%{_prefix}/%{_lib}/

pushd $FULLPATH
if [ "%{_lib}" = "lib" ]; then
ln -sf ../../../libstdc++.so.6.* libstdc++.so
ln -sf ../../../libgomp.so.1.* libgomp.so
ln -sf ../../../libmudflap.so.0.* libmudflap.so
ln -sf ../../../libmudflapth.so.0.* libmudflapth.so
else
ln -sf ../../../../%{_lib}/libstdc++.so.6.* libstdc++.so
ln -sf ../../../../%{_lib}/libgomp.so.1.* libgomp.so
ln -sf ../../../../%{_lib}/libmudflap.so.0.* libmudflap.so
ln -sf ../../../../%{_lib}/libmudflapth.so.0.* libmudflapth.so
fi
mv -f %{buildroot}%{_prefix}/%{_lib}/libstdc++.*a $FULLLPATH/
mv -f %{buildroot}%{_prefix}/%{_lib}/libsupc++.*a .
mv -f %{buildroot}%{_prefix}/%{_lib}/libgomp.*a .
mv -f %{buildroot}%{_prefix}/%{_lib}/libgomp.spec .
mv -f %{buildroot}%{_prefix}/%{_lib}/libmudflap{,th}.*a .

rm -f %{buildroot}%{_prefix}/%{_lib}/libgomp.so
rm -f %{buildroot}%{_prefix}/%{_lib}/libmudflap{,th}.so

%ifarch %{multilib_64_archs}
mkdir -p 32
ln -sf ../`echo ../../../../lib64/libstdc++.so.6.* | sed s~/../lib64/~/~` 32/libstdc++.so
ln -sf ../`echo ../../../../lib64/libgomp.so.1.* | sed s~/../lib64/~/~` 32/libgomp.so
rm -f libmudflap.so libmudflapth.so
echo 'INPUT ( %{_prefix}/lib64/'`echo ../../../../lib64/libmudflap.so.0.* | sed 's,^.*libm,libm,'`' )' > libmudflap.so
echo 'INPUT ( %{_prefix}/lib64/'`echo ../../../../lib64/libmudflapth.so.0.* | sed 's,^.*libm,libm,'`' )' > libmudflapth.so
echo 'INPUT ( %{_prefix}/lib/'`echo ../../../../lib64/libmudflap.so.0.* | sed 's,^.*libm,libm,'`' )' > 32/libmudflap.so
echo 'INPUT ( %{_prefix}/lib/'`echo ../../../../lib64/libmudflapth.so.0.* | sed 's,^.*libm,libm,'`' )' > 32/libmudflapth.so
mv -f %{buildroot}%{_prefix}/lib/libsupc++.*a 32/
mv -f %{buildroot}%{_prefix}/lib/libgomp.*a 32/
ln -sf ../../../%{multilib_32_arch}-%{_vendor}-%{_target_os}/%{gcc_dir_version}/libstdc++.a 32/libstdc++.a
ln -sf ../../../%{multilib_32_arch}-%{_vendor}-%{_target_os}/%{gcc_dir_version}/libmudflap.a 32/libmudflap.a
ln -sf ../../../%{multilib_32_arch}-%{_vendor}-%{_target_os}/%{gcc_dir_version}/libmudflapth.a 32/libmudflapth.a
%endif

# Strip debug info from Fortran/ObjC/Java static libraries
strip -g `find . \( -name libgomp.a \
		    -o -name libmudflap.a -o -name libmudflapth.a \
		    -o -name libgcc.a -o -name libgcov.a \) -a -type f`
popd
chmod 755 %{buildroot}%{_prefix}/%{_lib}/libgomp.so.1.*
chmod 755 %{buildroot}%{_prefix}/%{_lib}/libmudflap{,th}.so.0.*

mv $FULLPATH/include-fixed/syslimits.h $FULLPATH/include/syslimits.h
mv $FULLPATH/include-fixed/limits.h $FULLPATH/include/limits.h
for h in `find $FULLPATH/include -name \*.h`; do
  if grep -q 'It has been auto-edited by fixincludes from' $h; then
    rh=`grep -A2 'It has been auto-edited by fixincludes from' $h | tail -1 | sed 's|^.*"\(.*\)".*$|\1|'`
    diff -up $rh $h || :
    rm -f $h
  fi
done

cat > %{buildroot}%{_prefix}/bin/c89%{?binsuffix} <<"EOF"
#!/bin/sh
fl="-std=c89"
for opt; do
  case "$opt" in
    -ansi|-std=c89|-std=iso9899:1990) fl="";;
    -std=*) echo "`basename $0` called with non ANSI/ISO C option $opt" >&2
	    exit 1;;
  esac
done
exec gcc%{?binsuffix} $fl ${1+"$@"}
EOF
cat > %{buildroot}%{_prefix}/bin/c99%{?binsuffix} <<"EOF"
#!/bin/sh
fl="-std=c99"
for opt; do
  case "$opt" in
    -std=c99|-std=iso9899:1999) fl="";;
    -std=*) echo "`basename $0` called with non ISO C99 option $opt" >&2
	    exit 1;;
  esac
done
exec gcc%{?binsuffix} $fl ${1+"$@"}
EOF
chmod 755 %{buildroot}%{_prefix}/bin/c?9%{?binsuffix}

mkdir -p %{buildroot}%{_prefix}/sbin
%ifarch %{arm}
patch %{SOURCE1} < %{PATCH41}
%endif
gcc -static -Os %{SOURCE1} -o %{buildroot}%{_prefix}/sbin/libgcc%{?binsuffix}_post_upgrade
strip %{buildroot}%{_prefix}/sbin/libgcc%{?binsuffix}_post_upgrade

# Remove binaries we will not be including, so that they don't end up in
# gcc-debuginfo
rm -f %{buildroot}%{_prefix}/%{_lib}/{libffi*,libiberty.a}
rm -f $FULLEPATH/install-tools/{mkheaders,fixincl}
rm -f %{buildroot}%{_prefix}/lib/{32,64}/libiberty.a
%ifarch %{ix86} x86_64
%if !%{crossbuild}
rm -f %{buildroot}%{_prefix}/%{_lib}/libssp*
%endif
%endif

%ifarch %{multilib_64_archs}
# Remove libraries for the other arch on multilib arches
rm -f %{buildroot}%{_prefix}/lib/lib*.so*
rm -f %{buildroot}%{_prefix}/lib/lib*.a
%endif

# Rmove include-fixed
# /\/\/\
# native
%else
# cross
# \/\/\/
# additional install for cross
# remove some obsolete files
%if !%{accelerator_crossbuild}
#set -x
rm -rRf %buildroot/%{_prefix}/lib/libiberty.a
rm -rRf %buildroot/%{_prefix}/share
#set +x
%else
%if 0%{?gcc_package_version}
# Removed cross libraries
rm -rf %buildroot/%{_prefix}/%{cross_gcc_target_platform}/lib
%endif
# remove some obsolete files
rm -rRf %buildroot/%{_prefix}/lib/libiberty.a
rm -rRf %buildroot/%{_prefix}/share
# Fixed x86 dependencies
sed "s/@X86@/%{!?x64:x86}%{?x64}/g" -i %{_sourcedir}/baselibs.conf
%endif
# /\/\/\
# cross
%endif

cd ..

mkdir -p %{buildroot}%{_datadir}/license
COPYING3RUNTIME="libgcc libstdc++"
for pkg in $COPYING3RUNTIME; do
    cp gcc/COPYING3 %{buildroot}%{_datadir}/license/${pkg}%{?gcc_package_version}
    echo -e "\n\n\n\n\n" >> %{buildroot}%{_datadir}/license/${pkg}%{?gcc_package_version}
    cat COPYING.RUNTIME >> %{buildroot}%{_datadir}/license/${pkg}%{?gcc_package_version}
done

%if !%{crossbuild}
# checking and split packaging for native ...
# native
# \/\/\/

%check
%if 0
cd obj-%{gcc_target_platform}

# run the tests.
make %{?_smp_mflags} -k check ALT_CC_UNDER_TEST=gcc ALT_CXX_UNDER_TEST=g++ RUNTESTFLAGS="--target_board=unix/'{,-fstack-protector}'" || :
echo ====================TESTING=========================
( LC_ALL=C ../contrib/test_summary || : ) 2>&1 | sed -n '/^cat.*EOF/,/^EOF/{/^cat.*EOF/d;/^EOF/d;/^LAST_UPDATED:/d;p;}'
echo ====================TESTING END=====================
mkdir testlogs-%{_target_platform}-%{version}-%{release}
for i in `find . -name \*.log | grep -F testsuite/ | grep -v 'config.log\|acats\|ada'`; do
  ln $i testlogs-%{_target_platform}-%{version}-%{release}/ || :
done
tar cf - testlogs-%{_target_platform}-%{version}-%{release} | bzip2 -9c \
  | uuencode testlogs-%{_target_platform}.tar.bz2 || :
rm -rf testlogs-%{_target_platform}-%{version}-%{release}

%endif

%clean
rm -rf %{buildroot}

%post -p /sbin/ldconfig

%postun -p /sbin/ldconfig

%post -n libgcc%{?gcc_package_version}
%{_prefix}/sbin/libgcc%{?binsuffix}_post_upgrade
rm -f %{_prefix}/sbin/libgcc%{?binsuffix}_post_upgrade

%postun -n libgcc%{?gcc_package_version} -p /sbin/ldconfig

%post -n libstdc++%{?gcc_package_version} -p /sbin/ldconfig

%postun -n libstdc++%{?gcc_package_version} -p /sbin/ldconfig

%post -n libgomp%{?gcc_package_version} -p /sbin/ldconfig

%postun -n libgomp%{?gcc_package_version} -p /sbin/ldconfig

%post -n libmudflap%{?gcc_package_version} -p /sbin/ldconfig

%postun -n libmudflap%{?gcc_package_version} -p /sbin/ldconfig

%files
%defattr(-,root,root,-)
%{_prefix}/bin/cc%{?binsuffix}
%{_prefix}/bin/c89%{?binsuffix}
%{_prefix}/bin/c99%{?binsuffix}
%{_prefix}/bin/gcc%{?binsuffix}
%{_prefix}/bin/gcov%{?binsuffix}
%{_prefix}/bin/%{gcc_target_platform}-gcc%{?binsuffix}
%{_prefix}/bin/%{gcc_target_platform}-gcc-%{?gcc_dir_version}
%{_mandir}/man1/gcc%{?binsuffix}.1*
%{_mandir}/man1/gcov%{?binsuffix}.1*
%dir %{_prefix}/lib/gcc
%dir %{_prefix}/lib/gcc/%{gcc_target_platform}
%dir %{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}
%dir %{_libexecdir}/gcc
%dir %{_libexecdir}/gcc/%{gcc_target_platform}
%dir %{_libexecdir}/gcc/%{gcc_target_platform}/%{gcc_dir_version}
%dir %{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include

# Shouldn't include all files under this fold, split to diff pkgs
#%{_libexecdir}/gcc/%{gcc_target_platform}/%{gcc_dir_version}/*
%{_libexecdir}/gcc/%{gcc_target_platform}/%{gcc_dir_version}/lto1
%{_libexecdir}/gcc/%{gcc_target_platform}/%{gcc_dir_version}/lto-wrapper
%{_libexecdir}/gcc/%{gcc_target_platform}/%{gcc_dir_version}/collect2
%{_libexecdir}/gcc/%{gcc_target_platform}/%{gcc_dir_version}/install-tools/*
%{_libexecdir}/gcc/%{gcc_target_platform}/%{gcc_dir_version}/liblto_plugin.*
%dir %{_libexecdir}/gcc/%{gcc_target_platform}/%{gcc_dir_version}/plugin
%{_libexecdir}/gcc/%{gcc_target_platform}/%{gcc_dir_version}/plugin/*

%dir %{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/plugin
%dir %{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/plugin/include
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/plugin/include/*

# Shouldn't include all files under this fold, split to diff pkgs
#%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/*
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/stddef.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/stdarg.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/stdfix.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/varargs.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/float.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/limits.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/stdbool.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/iso646.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/syslimits.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/unwind.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/omp.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/stdint.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/stdint-gcc.h
%ifarch %{ix86} x86_64
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/mmintrin.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/xmmintrin.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/emmintrin.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/pmmintrin.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/tmmintrin.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/ammintrin.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/smmintrin.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/nmmintrin.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/bmmintrin.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/wmmintrin.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/immintrin.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/avxintrin.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/bmiintrin.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/x86intrin.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/fma4intrin.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/xopintrin.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/lwpintrin.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/abmintrin.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/popcntintrin.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/ia32intrin.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/mm_malloc.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/mm3dnow.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/cpuid.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/cross-stdarg.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/ssp/ssp.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/ssp/stdio.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/ssp/string.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/ssp/unistd.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/tbmintrin.h
%endif

%dir %{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include-fixed
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include-fixed/README
%ifnarch %{arm}
#kernel 3.4 upstream removed a.out.h for arm arch
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include-fixed/linux/a.out.h
%endif
# For ARM port
%ifarch %{arm}
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/arm_neon.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/mmintrin.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/ssp/ssp.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/ssp/stdio.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/ssp/string.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/ssp/unistd.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/stdfix.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/install-tools
%endif

%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/crt*.o
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/libgcc.a
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/libgcov.a
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/libgcc_eh.a
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/libgcc_s.so
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/libgomp.spec
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/libgomp.a
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/libgomp.so

# libmudflap
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/include/mf-runtime.h
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/libmudflap.a
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/libmudflapth.a
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/libmudflap.so
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/libmudflapth.so

%ifarch %{multilib_64_archs}
%dir %{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/32
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/32/crt*.o
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/32/libgcc.a
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/32/libgcov.a
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/32/libgcc_eh.a
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/32/libgcc_s.so
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/32/libgomp.a
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/32/libgomp.so
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/32/libmudflap.a
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/32/libmudflapth.a
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/32/libmudflap.so
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/32/libmudflapth.so
%endif
%dir %{_libexecdir}/getconf
%{_libexecdir}/getconf/default
%doc gcc/README*  gcc/COPYING*
%manifest gcc.manifest

%files locale
%defattr(-,root,root,-)
%{_datadir}/locale/be/LC_MESSAGES/gcc.mo
%{_datadir}/locale/da/LC_MESSAGES/gcc.mo
%{_datadir}/locale/de/LC_MESSAGES/gcc.mo
%{_datadir}/locale/el/LC_MESSAGES/gcc.mo
%{_datadir}/locale/es/LC_MESSAGES/gcc.mo
%{_datadir}/locale/fi/LC_MESSAGES/gcc.mo
%{_datadir}/locale/fr/LC_MESSAGES/gcc.mo
%{_datadir}/locale/id/LC_MESSAGES/gcc.mo
%{_datadir}/locale/ja/LC_MESSAGES/gcc.mo
%{_datadir}/locale/nl/LC_MESSAGES/gcc.mo
%{_datadir}/locale/ru/LC_MESSAGES/gcc.mo
%{_datadir}/locale/sr/LC_MESSAGES/gcc.mo
%{_datadir}/locale/sv/LC_MESSAGES/gcc.mo
%{_datadir}/locale/tr/LC_MESSAGES/gcc.mo
%{_datadir}/locale/vi/LC_MESSAGES/gcc.mo
%{_datadir}/locale/zh_CN/LC_MESSAGES/gcc.mo
%{_datadir}/locale/zh_TW/LC_MESSAGES/gcc.mo
%manifest gcc.manifest

%files -n cpp%{?gcc_package_version}
%defattr(-,root,root,-)
/lib/cpp%{?binsuffix}
%{_prefix}/bin/cpp%{?binsuffix}
%{_mandir}/man1/cpp%{?binsuffix}.1*
%dir %{_libexecdir}/gcc
%dir %{_libexecdir}/gcc/%{gcc_target_platform}
%dir %{_libexecdir}/gcc/%{gcc_target_platform}/%{gcc_dir_version}
%{_libexecdir}/gcc/%{gcc_target_platform}/%{gcc_dir_version}/cc1
%manifest gcc.manifest

%files -n libgcc%{?gcc_package_version}
%defattr(-,root,root,-)
/%{_lib}/libgcc_s-%{gcc_dir_version}.so.1
/%{_lib}/libgcc_s.*
/%{_libdir}/libgcc_s.*
%{_prefix}/sbin/libgcc%{?binsuffix}_post_upgrade
%doc gcc/COPYING.LIB
%{_datadir}/license/libgcc%{?gcc_package_version}
%manifest gcc.manifest

# For ARM port
%ifarch %{arm}
%{_prefix}/%{_lib}/libssp*
%endif

%files c++
%defattr(-,root,root,-)
%ifnarch %{arm}
%{_prefix}/bin/%{gcc_target_platform}-*++%{?binsuffix}
%endif
%{_prefix}/bin/g++%{?binsuffix}
%{_prefix}/bin/c++%{?binsuffix}
%{_prefix}/bin/%{gcc_target_platform}-c++%{?binsuffix}
%{_prefix}/bin/%{gcc_target_platform}-g++%{?binsuffix}
%{_mandir}/man1/g++%{?binsuffix}.1*
%dir %{_prefix}/lib/gcc
%dir %{_prefix}/lib/gcc/%{gcc_target_platform}
%dir %{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}
%dir %{_libexecdir}/gcc
%dir %{_libexecdir}/gcc/%{gcc_target_platform}
%dir %{_libexecdir}/gcc/%{gcc_target_platform}/%{gcc_dir_version}
%{_libexecdir}/gcc/%{gcc_target_platform}/%{gcc_dir_version}/cc1plus
%ifarch %{multilib_64_archs}
%dir %{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/32
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/32/libstdc++.so
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/32/libstdc++.a
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/32/libsupc++.a
%endif
%ifarch %{multilib_64_archs}
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/libstdc++.so
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/libsupc++.a
%endif
%manifest gcc.manifest

%files -n libstdc++%{?gcc_package_version}
%defattr(-,root,root,-)
%{_prefix}/%{_lib}/libstdc++.*
%dir %{_datadir}/gdb
%dir %{_datadir}/gdb/auto-load
%dir %{_datadir}/gdb/auto-load/%{_prefix}
%dir %{_datadir}/gdb/auto-load/%{_prefix}/%{_lib}/
%{_datadir}/gdb/auto-load/%{_prefix}/%{_lib}/libstdc*gdb.py*
%dir %{_prefix}/share/gcc-%{gcc_dir_version}
%{_prefix}/share/gcc-%{gcc_dir_version}/python
%{_datadir}/license/libstdc++%{?gcc_package_version}
%manifest gcc.manifest

%files -n libstdc++%{?gcc_package_version}-devel
%defattr(-,root,root,-)
%dir %{_prefix}/include/c++
%dir %{_prefix}/include/c++/%{gcc_dir_version}
%{_prefix}/include/c++/%{gcc_dir_version}/[^gjos]*
%{_prefix}/include/c++/%{gcc_dir_version}/os*
%{_prefix}/include/c++/%{gcc_dir_version}/s[^u]*
%dir %{_prefix}/lib/gcc
%dir %{_prefix}/lib/gcc/%{gcc_target_platform}
%dir %{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/libstdc++.a
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/libsupc++.a
%ifnarch  %{multilib_64_archs}
%{_prefix}/lib/gcc/%{gcc_target_platform}/%{gcc_dir_version}/libstdc++.so
%endif

%files -n libgomp%{?gcc_package_version}
%defattr(-,root,root,-)
%{_prefix}/%{_lib}/libgomp.so.*
%{_infodir}/libgomp.info.gz
%manifest gcc.manifest

%files -n libmudflap%{?gcc_package_version}
%defattr(-,root,root,-)
%{_prefix}/%{_lib}/libmudflap.so.*
%{_prefix}/%{_lib}/libmudflapth.so.*
%manifest gcc.manifest

# /\/\/\
# native
%else
# cross
# \/\/\/
%files
%defattr(-,root,root,-)
%{_prefix}
%manifest gcc.manifest
# /\/\/\
# cross
%endif

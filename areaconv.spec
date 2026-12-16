Name: areaconv
Version: 1.0
Release: alt1
Summary: Command-line area unit converter
License: MIT
Group: Sciences/Other
Source: %name-%version.tar
BuildRequires: gcc autoconf automake libtool gettext gettext-tools
BuildRequires: doxygen

%package devel
Summary: Development files for areaconv
Group: Development/C
Requires: %name = %version-%release

%description devel
Header and linker symlink for developing with libarea.

%description
Small command-line converter for eight common area units.

%prep
%setup

%build
%autoreconf
%configure
%make_build
%make_build docs

%check
%make_build check

%install
%makeinstall_std
%find_lang %name
install -d %buildroot%_docdir/%name
cp -a doc/api/html %buildroot%_docdir/%name/

%files -f %name.lang
%doc README.md LICENSE
%_docdir/%name/html
%_bindir/areaconv
%_libdir/libarea.so.0
%_libdir/libarea.so.0.0.0
%_mandir/man1/areaconv.1*

%files devel
%_libdir/libarea.so
%_includedir/area.h

%changelog
* Wed Dec 16 2026 Areaconv contributors <alex@example.org> 1.0-alt1
- Initial version.

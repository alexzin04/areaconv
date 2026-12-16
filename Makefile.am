ACLOCAL_AMFLAGS = -I m4
SUBDIRS = po src tests
man_MANS = doc/areaconv.1
EXTRA_DIST = LICENSE README.md areaconv.spec Doxyfile.in doc/areaconv.1 tests/test-cli.sh

.PHONY: docs
docs:
	$(DOXYGEN) $(srcdir)/Doxyfile.in

check-local:
	$(SHELL) $(srcdir)/tests/test-cli.sh

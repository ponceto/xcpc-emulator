#!/bin/sh
#
# ci-build-debian.sh - Copyright (c) 2001-2026 - Olivier Poncet
#
# This program is free software: you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation, either version 2 of the License, or
# (at your option) any later version.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with this program.  If not, see <http://www.gnu.org/licenses/>.
#

# ----------------------------------------------------------------------------
# settings
# ----------------------------------------------------------------------------

arg_topdir="$(pwd)"
arg_parent="$(dirname "${arg_topdir}")"
arg_distdir="${arg_topdir}/_dist"
arg_basename='xcpc'
arg_major="$(sed -n -e 's/^m4_define(\[pkg_major_version\], *\[\([0-9]\+\)\])$/\1/p' configure.ac 2>/dev/null)"
arg_minor="$(sed -n -e 's/^m4_define(\[pkg_minor_version\], *\[\([0-9]\+\)\])$/\1/p' configure.ac 2>/dev/null)"
arg_micro="$(sed -n -e 's/^m4_define(\[pkg_micro_version\], *\[\([0-9]\+\)\])$/\1/p' configure.ac 2>/dev/null)"
arg_codename="$(sed -n -e 's/^VERSION_CODENAME=//p' /etc/os-release 2>/dev/null)"
arg_version="${arg_major:-not-set}.${arg_minor:-not-set}.${arg_micro:-not-set}"

# ----------------------------------------------------------------------------
# sanity checks
# ----------------------------------------------------------------------------

if [ "$(echo "${arg_version}" | grep '^[0-9]\+\.[0-9]\+\.[0-9]\+$')" = '' ]
then
    echo "*** version not found ***"
    exit 1
fi

if [ "${arg_codename:-not-set}" = 'not-set' ]
then
    echo "*** codename not found ***"
    exit 1
fi

# ----------------------------------------------------------------------------
# check logname
# ----------------------------------------------------------------------------

if [ "${LOGNAME:-not-set}" = 'not-set' ]
then
    export LOGNAME="$(whoami)"
fi

# ----------------------------------------------------------------------------
# debug
# ----------------------------------------------------------------------------

set -x

# ----------------------------------------------------------------------------
# bump package version
# ----------------------------------------------------------------------------

pkg_epoch="$(date -u -d "${CI_PIPELINE_CREATED_AT:-now}" '+%s')"
pkg_version="${arg_version}~${arg_codename}"
pkg_message='Release build.'
if [ "${CI:-not-set}" != 'not-set' ] && [ "${CI_COMMIT_BRANCH:-not-set}" != 'release' ]
then
    pkg_version="${pkg_version}+$(date -u -d "@${pkg_epoch}" '+%Y%m%d%H%M%S')"
    pkg_message='Automated CI build.'
fi
pkg_maintainer="$(sed -n -e 's/^Maintainer: *//p' debian/control)"
pkg_changelog='debian/changelog'
pkg_tmpfile='debian/changelog.tmp'
{
    echo "${arg_basename} (${pkg_version}) ${arg_codename}; urgency=medium"
    echo ''
    echo "  * ${pkg_message}"
    echo ''
    echo " -- ${pkg_maintainer}  $(date -R -d "@${pkg_epoch}")"
    echo ''
    cat "${pkg_changelog}"
} > "${pkg_tmpfile}"                                                 || exit 1
mv "${pkg_tmpfile}" "${pkg_changelog}"                               || exit 1

# ----------------------------------------------------------------------------
# build the debian package
# ----------------------------------------------------------------------------

dpkg-buildpackage --build=full --no-sign                             || exit 1

# ----------------------------------------------------------------------------
# create the dist directory
# ----------------------------------------------------------------------------

mkdir -p "${arg_distdir}"                                            || exit 1

# ----------------------------------------------------------------------------
# move the packages to the dist directory
# ----------------------------------------------------------------------------

mv "${arg_parent}/${arg_basename}_${pkg_version}".tar.xz       "${arg_distdir}" || exit 1
mv "${arg_parent}/${arg_basename}_${pkg_version}".dsc          "${arg_distdir}" || exit 1
mv "${arg_parent}/${arg_basename}_${pkg_version}"_*.buildinfo  "${arg_distdir}" || exit 1
mv "${arg_parent}/${arg_basename}_${pkg_version}"_*.changes    "${arg_distdir}" || exit 1
mv "${arg_parent}/${arg_basename}_${pkg_version}"_*.deb        "${arg_distdir}" || exit 1
mv "${arg_parent}/${arg_basename}-dbgsym_${pkg_version}"_*.deb "${arg_distdir}" || exit 1

# ----------------------------------------------------------------------------
# End-Of-File
# ----------------------------------------------------------------------------

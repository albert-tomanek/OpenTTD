/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/**
 * @file safeguards.h A number of safeguards to prevent using unsafe methods.
 *
 * Unsafe methods are, for example, strndup and strncpy because they may leave the
 * string without a null termination, but also strdup and strndup because they can
 * return nullptr and then all strdups would need to be guarded against.
 */

#ifndef SAFEGUARDS_H
#define SAFEGUARDS_H

/* Ignore everything in here for doxygen. These should not be used, so also not show up in the documentation. */
#ifndef DOXYGEN_API

// Qt branch: Qt headers use these -- don't undef them. OpenTTD code will still not use them as they persist in the upstream branch.

#include "scopefn.h"    // include this everywhere

#endif /* DOXYGEN_API */
#endif /* SAFEGUARDS_H */

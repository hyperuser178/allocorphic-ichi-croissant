// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2025 Project Author(s)
//<!--10-|------20-|------30-|------40-|------50-|------60-|------70-|-75->
// stdafx.h : include file for standard system include files,
//  or project specific include files that are used frequently,
//  but are changed infrequently
//
#if !defined(ICHI_AFX_STDAFX_H__4C7DFCD2_4DDA_4795_AA1D_465ECCE05286__INCLUDED_)
#define      ICHI_AFX_STDAFX_H__4C7DFCD2_4DDA_4795_AA1D_465ECCE05286__INCLUDED_
//
#include <stdio.h>
#include <stdlib.h>
// TODO: reference additional headers your program requires here
#if !defined(ICHI_ELLIST_DTYPE)
#define      ICHI_ELLIST_DTYPE int
#endif    // ICHI_ELLIST_DTYPE
#if !defined(ICHI_ELLIST_PTYPE)     // Actually, "P" in "PTYPE" refers
#define      ICHI_ELLIST_PTYPE int  //  to Index rahter than Pointer.
#endif    // ICHI_ELLIST_PTYPE
#if !defined(ICHI_ELLIST_PNULL)
#define      ICHI_ELLIST_PNULL -1
#endif    // ICHI_ELLIST_PNULL
#if !defined(ICHI_ELLIST_LENGTH_DEFAULT)
#define      ICHI_ELLIST_LENGTH_DEFAULT 10000
#endif    // ICHI_ELLIST_LENGTH_DEFAULT
//{{AFX_INSERT_LOCATION}}
#endif    // ICHI_AFX_STDAFX_H__4C7DFCD2_4DDA_4795_AA1D_465ECCE05286__INCLUDED_
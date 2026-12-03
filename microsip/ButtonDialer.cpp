/*
 * Copyright (C) 2011-2026 MicroSIP (http://www.microsip.org)
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
 */

#include "stdafx.h"
#include "ButtonDialer.h"
#include "Strsafe.h"
#include "const.h"

/////////////////////////////////////////////////////////////////////////////
// CButtonDialer

CButtonDialer::CButtonDialer()
{
	forceNumeric = false;
	m_map.SetAt(_T("1"), _T(""));
	m_map.SetAt(_T("2"), _T("ABC"));
	m_map.SetAt(_T("3"), _T("DEF"));
	m_map.SetAt(_T("4"), _T("GHI"));
	m_map.SetAt(_T("5"), _T("JKL"));
	m_map.SetAt(_T("6"), _T("MNO"));
	m_map.SetAt(_T("7"), _T("PQRS"));
	m_map.SetAt(_T("8"), _T("TUV"));
	m_map.SetAt(_T("9"), _T("WXYZ"));
	m_map.SetAt(_T("0"), _T(""));
	m_map.SetAt(_T("*"), _T(""));
	m_map.SetAt(_T("#"), _T(""));
}

CButtonDialer::~CButtonDialer()
{
	CloseTheme();
}


BEGIN_MESSAGE_MAP(CButtonDialer, CButton)
	ON_WM_THEMECHANGED()
	ON_WM_MOUSEMOVE()
	ON_WM_SIZE()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CButtonDialer message handlers

void CButtonDialer::PreSubclassWindow()
{
	OpenTheme();

	HFONT hFont = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
	LOGFONT lf;
	GetObject(hFont, sizeof(LOGFONT), &lf);
	lf.lfHeight = 12;
	CDC *pDC = GetDC();
	if (pDC) {
		dpiY = GetDeviceCaps(pDC->m_hDC, LOGPIXELSY);
		lf.lfHeight = MulDiv(lf.lfHeight, dpiY, 96);
		ReleaseDC(pDC);
	}
	else {
		dpiY = 96;
	}
	StringCchCopy(lf.lfFaceName, LF_FACESIZE, _T("Segoe UI"));
	m_FontLetters.CreateFontIndirect(&lf);

	DWORD dwStyle = ::GetClassLong(m_hWnd, GCL_STYLE);
	dwStyle &= ~CS_DBLCLKS;
	::SetClassLong(m_hWnd, GCL_STYLE, dwStyle);
}

LRESULT CButtonDialer::OnThemeChanged()
{
	CloseTheme();
	OpenTheme();
	return 0L;
}

void CButtonDialer::OnSize(UINT type, int w, int h)
{
	CButton::OnSize(type, w, h);
}

void CButtonDialer::OnMouseMove(UINT nFlags, CPoint point)
{
	CRect rect;
	GetClientRect(&rect);
	if (rect.PtInRect(point)) {
		if (GetCapture() != this) {
			SetCapture();
			Invalidate();
		}
	}
	else {
		ReleaseCapture();
		Invalidate();
	}
}

void CButtonDialer::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	CDC dc;
	dc.Attach(lpDrawItemStruct->hDC);
	CRect rt = lpDrawItemStruct->rcItem;
	dc.FillSolidRect(rt, RGB(20, 21, 23)); // #141517 fundo escuro MAWE TI
	dc.SetBkMode(TRANSPARENT);

	UINT state = lpDrawItemStruct->itemState;
	bool isPressed = (state & ODS_SELECTED) != 0;
	bool isHot = (GetCapture() == this);

	COLORREF fillClr = RGB(35, 38, 45);      // #23262d normal
	COLORREF borderClr = RGB(44, 47, 54);    // #2c2f36 borda sutil
	COLORREF textClr = RGB(243, 244, 246);   // #f3f4f6 branco suave
	COLORREF subClr = RGB(156, 163, 175);    // #9ca3af cinza letras

	if (isPressed) {
		fillClr = RGB(217, 54, 78);          // #d9364e carmim MAWE TI
		borderClr = RGB(217, 54, 78);
		textClr = RGB(255, 255, 255);
		subClr = RGB(255, 228, 232);
	}
	else if (isHot) {
		fillClr = RGB(46, 50, 60);           // #2e323c hover
		borderClr = RGB(217, 54, 78);        // #d9364e destaque carmim
	}

	CRect btnRt = rt;
	btnRt.DeflateRect(1, 1);
	int radius = MulDiv(10, dpiY, 96);

	CBrush br(fillClr);
	CPen pen(PS_SOLID, 1, borderClr);
	CBrush* pOldBr = dc.SelectObject(&br);
	CPen* pOldPen = dc.SelectObject(&pen);
	dc.RoundRect(btnRt, CPoint(radius, radius));
	dc.SelectObject(pOldBr);
	dc.SelectObject(pOldPen);

	CRect rtl = btnRt;
	if (isPressed) {
		rtl.OffsetRect(0, 1);
	}

	CString strTemp;
	GetWindowText(strTemp);

	int x12 = MulDiv(12, dpiY, 96);
	int x14 = MulDiv(14, dpiY, 96);
	int x4 = MulDiv(4, dpiY, 96);

	CString letters;
	COLORREF crOldColor = dc.SetTextColor(textClr);
	if (!forceNumeric && m_map.Lookup(strTemp, letters)) {
		rtl.left += x14;
		dc.DrawText(strTemp, rtl, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
		HFONT hOldFont = (HFONT)SelectObject(dc.m_hDC, m_FontLetters);
		rtl.left += x12;
		rtl.right -= x4;
		dc.SetTextColor(subClr);
		dc.DrawText(letters, rtl, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
		SelectObject(dc.m_hDC, hOldFont);
	}
	else {
		dc.SetTextColor(forceNumeric ? textClr : subClr);
		dc.DrawText(strTemp, rtl, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
	}
	dc.SetTextColor(crOldColor);
	dc.Detach();
}

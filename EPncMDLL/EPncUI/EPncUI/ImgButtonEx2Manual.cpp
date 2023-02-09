// ImgButtonEx2Manual.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EPncUI.h"
#include "ImgButtonEx2Manual.h"


// CImgButtonEx2Manual

IMPLEMENT_DYNAMIC(CImgButtonEx2Manual, CImgButtonEx2)

CImgButtonEx2Manual::CImgButtonEx2Manual()
{

}

CImgButtonEx2Manual::~CImgButtonEx2Manual()
{

}

//////////////////////////////////////////////////////////////////////////

BEGIN_MESSAGE_MAP(CImgButtonEx2Manual, CImgButtonEx2)
END_MESSAGE_MAP()

//////////////////////////////////////////////////////////////////////////
// CImgButtonEx2Manual 메시지 처리기입니다.
//////////////////////////////////////////////////////////////////////////

// 버튼 이미지에 Name을 출력 한다 
void CImgButtonEx2Manual::after_create()
{
	hcutil::CCanvasCELayer* pLayer = NULL;
	
	hfnt_.CreateFont( 
		24, 0, 
		0, 0, FW_BOLD, //FW_NORMAL, 
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Arial") ); //_T("Courier New") ); //_T("MS Sans Serif") );

	for (int i = 0; i<IMAGE_NUM; i++)
	{
		pLayer = pCanvas_->GetCanvasCELayerMgr()->Get(i);
		if (pLayer)
		{
			CFont* p = pLayer->SelectObject(&hfnt_);
			int bkmode = pLayer->SetBkMode(TRANSPARENT);
			COLORREF clr = pLayer->SetTextColor(RGB(240, 240, 240));
		
			CRect rect(0, 0, pCanvas_->GetWidth(), pCanvas_->GetHeight());
			pLayer->DrawText(strDisplayName_, &rect, DT_CENTER|DT_VCENTER|DT_SINGLELINE);
		
			pLayer->SelectObject(p);
			pLayer->SetBkMode(bkmode);
			pLayer->SetTextColor(clr);
		}
	}
}

// 버튼 이미지를 업데이트 한다 
void CImgButtonEx2Manual::update()
{
	CImgButtonEx2::update();
}


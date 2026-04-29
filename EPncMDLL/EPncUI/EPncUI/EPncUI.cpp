// EPncUI.cpp : 응용 프로그램에 대한 클래스 동작을 정의합니다.
//

#include "stdafx.h"
#include "EPncUI.h"
#include "EPncUIDlg.h"
#include "EPncUIDlg2.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CEPncUIApp

BEGIN_MESSAGE_MAP(CEPncUIApp, CWinApp)
END_MESSAGE_MAP()


// CEPncUIApp 생성
CEPncUIApp::CEPncUIApp()
	: CWinApp()
{
	// TODO: 여기에 생성 코드를 추가합니다.
	// InitInstance에 모든 중요한 초기화 작업을 배치합니다.
}

// 유일한 CEPncUIApp 개체입니다.
CEPncUIApp theApp;

// CEPncUIApp 초기화

BOOL CEPncUIApp::InitInstance()
{
	// 2022.12.03 
// 	_CrtDumpMemoryLeaks();
// 	_CrtSetBreakAlloc(2474);

	// 표준 초기화
	// 이들 기능을 사용하지 않고 최종 실행 파일의 크기를 줄이려면
	// 아래에서 필요 없는 특정 초기화 
	// 루틴을 제거해야 합니다.
	// 해당 설정이 저장된 레지스트리 키를 변경하십시오.
	// TODO: 이 문자열을 회사 또는 조직의 이름과 같은
	// 적절한 내용으로 수정해야 합니다.
	SetRegistryKey(_T("로컬 응용 프로그램 마법사에서 생성된 응용 프로그램"));


// 	P_VERSION = _T("DS200-20160504-1620-release");		//
// 	P_VERSION = _T("DS200-20160505-1200-release");			// log 사용가능 
															// 에러 메시지에 번호 추가 
// 	P_VERSION = _T("DS200-20160506-1530-release");			// toStop 기능 수정 
// 	P_VERSION = _T("DS200-20160506-1700-release");			// DoorOpen시 Pasue 기능 수정 
// 	P_VERSION = _T("DS200-20160508-1800-release");			// Servo-Off 버튼 추가 
															// Running 중 EMO 안되는 현상 (조건이 다시 변경됨)
															// M30 뒤에 Enter 없을 경우, 가공이 안끝나는 현상 수정 

// 	P_VERSION = _T("DS200-20160518-TEST");					// 잔 버그 1차 수정 
// 	P_VERSION = _T("DS200-20160522-TEST");					// 잔 버그 1차 수정 
// 	P_VERSION = _T("DS200-20160523-TEST");					// Auto Cal. Auto Teaching 수정 
// 	P_VERSION = _T("DS200-20160524-0000");					// Auto Cal. 버그수정 												
// 	P_VERSION = _T("DS200-20160524-1200");					// RND 비번 변경 100321
															// Tool. Auto Teaching 완료 

// 	P_VERSION = _T("DS200-20160525-1600-debug");			// 
// 	P_VERSION = _T("maxx-link test");
// 	P_VERSION = _T("DS200-20160526-0000-test");				// 

// 	P_VERSION = _T("DS200-20160530-1130-release");			// 
// 	P_VERSION = _T("DS200-20160530-1700-release");			// SoftLimit 설정 기능 수정 완료	
// 	P_VERSION = _T("DS200-20160602-1340-release");			// 
// 	P_VERSION = _T("DS200-20160602-2050-release");			// 
// 	P_VERSION = _T("DS200-20160603-0230-release");			// 
// 	P_VERSION = _T("DS200-20160603-0320-release");			// 
// 	P_VERSION = _T("DS200-20160603-0420-release");			// 
// 	P_VERSION = _T("DS200-20160604-1330-release");			// 
// 	P_VERSION = _T("DS200-20160604-1950-release");			// 
// 	P_VERSION = _T("DS200-20160604-2235-release");			// 
//	P_VERSION = _T("DS200-20160607-1445-release");			// 
// 	P_VERSION = _T("DS200-20160607-2010-release");			// 
// 	P_VERSION = _T("DS200-20160608-1440-release");			// 
// 	P_VERSION = _T("DS200-20160609-1020-release");			// Multi Origin 결과 데이터 갱신 버그 수정 
															
//	P_VERSION = _T("DS200-20160610-1510-release");			// - Multi Origin 측정시. Z축 측정시 측정된 환봉크기 사용
															// - 이어서 실행시 튀는 현상 수정 => profile  위치 변경 
	
// 	P_VERSION = _T("DS200-20160611-1600-release");
															// - 예상 종료 시간 10% 줄여서 표시 
															// - ReadyPos 기능 수정 (4축. Z->X->A->Y, 5축은 그대로)
															// - Auto Cal/Teaching 동작 진행상태 표시 및 완료 알림 메시지 표시 
															// - Multi Origin 완료 후 저장여부 확인 

// 	P_VERSION = _T("DS200-20160615-1100-release");			// - Setup -> Tool 에서 spindle 동작중 다른 버튼 disable 
															// - Multi Origin 측정 파라메타 변경 
															// - Auto Cal./Touch 동작중 메뉴버튼 disable 

// 	P_VERSION = _T("DS200-20160621-1500-release");			// - Flow Sensor 에러 처리 기능 추가 
															// - RND_STATE 응답에 에러가 있을 경우, 에러 메시지 표시 기능 추가 

// 	P_VERSION = _T("DS200-20160622-1900-release");			// - Tool 번호 저장 기능 (저장 및 초기화시 리스토어 기능)

// 	P_VERSION = _T("DS200-20160625-1020-release");			// - rnd_state, rnd_statue 명령의 응답으로 NULL이 왔을 경우, 에러 메시지에 추가 
															// - setup->tool에서 collet이 열려 있을 경우, spindle run 버튼 disable (ok)
															// - setup->tool에서 매뉴얼 동작 중 버튼 disable  
															// - flow sensor 에러 처리 기능. 디버깅 완료

// 	P_VERSION = _T("DS200-20160625-1730-sub-ver-for-ch");	// - RND_STATE 응답 중 Tool_Length 제거 (중국 4WA 대응)

// 	P_VERSION = _T("DS200-20160708-test");					// - ZOrigin Offset 결과비교 수정 
// 	P_VERSION = _T("DS200-20160708-1630-release");			// - ZOrigin Offset 결과비교 수정 
// 	P_VERSION = _T("DS200-20160713-1040-release");			// - M148후 툴번호 리셋안되는 현상 수정 (M139실행)
															// - 사용할 툴이 없을 경우(연관툴ON), run 상태 유지되는 현상 수정 
															// - isMotorStop 에서 속도 값을 0.05에서 0.2로 수정 

// 	P_VERSION = _T("DS200-20160718-1700-release");			// - Multi-Origin 측정 파라메타 변경 (Y축 측정위치를 G57/G56 따로 관리)

// 	P_VERSION = _T("DS200-20160720-1640-release");			// - Setup의 각 page 매뉴버튼 수정 (Save to File, Load from File)

// 	P_VERSION = _T("DS200-20160720-1640-release");			// - Setup의 각 page 매뉴버튼 수정 (Save to File, Load from File)
															// - Setup -> Tool 화면의 버튼이 깜박이는 현상 수정 

//	P_VERSION = _T("DS200-20160727-1040-release");			// - maxxlink 적용 
															// - NC File Check 옵션에 "profile" 명령 추가 

// 	P_VERSION = _T("DS200-20160728-1400-release");			// - maxxlink 적용 
															// - NC File Check 옵션에 "profile" 명령 추가 
															// - 4WA 모델 추가 
															// - FileReceiver2 버전 표시 

//	P_VERSION = _T("DS200-20160729-1400-release");			// - maxxlink 버그 수정 
															// - coord-offset upload 로그 기록 추가 
															// - teaching-point upload 로그 기록 추가 


//	P_VERSION = _T("DS200-20160801-1630-release");			// - 
//	P_VERSION = _T("DS200-20160810-1550-release");			// - air purge on/off 수정. stop/error 시 20초 후 off 
															// - remain milling time 시간 늘어나는 형상 수정 
															// - setup -> teaching 화면 전환시 coordinate offset 데이터 갱신 안되는 현상 수정 

// 	P_VERSION = _T("DS200-20160816-1420-release");			// - error 상태에서 setup -> coordinate offset 데이커를 읽지 못 하는 현상 수정 
// 	P_VERSION = _T("DS200-20160816-1640-release");			// - multi-origin. auto teaching시 tool 교체 후 coordinate offset 값을 ㅤㅇㅣㄽ어 오도록 수정 

// 	P_VERSION = _T("DS200-20160819-1500-release");			// Operation 화면에서 NC-File 선택 영역 크기 조정 
															// Operation 화면에 선택된 NC-File 개수 출력 
// 	P_VERSION = _T("DS200-20160824-1030-release");			// SABHO (Set Home Offset A/B) 명령 추가 및 Setup->System에 버튼 추가 

// 	P_VERSION = _T("DS200-20160829-1530-release");			// do_measure 함수에 로그 기록 추가 
// 															// multi origin 측정시 x축 측정 결과가 다르면 에러. PNC_ERR_MEASURE_RETURN_SAME_DATA
// 															// Operation 화면의 NC-File List에서 선택 방법을 Select->Checking 에서 Checking 만 하도룩 수정 (Select 간소화)
// 	P_VERSION = _T("DS200-20160829-1530-TEST");				// do_measure 함수에 로그 기록 추가 
//	P_VERSION = _T("DS200-20160912-1430-release");			// auto cal. 중 z-originoffset 측정 결과를 a축 결과에서 z축 결과가 0.005 이하인지 확인하도록 수정 
															// 남은 가공시간 계산식 변경 완료 
//	P_VERSION = _T("DS200-20160921-1010-release");			// 가공중 Door가 열려서 Pause 되었을 경우, 메시지 박스 띄우도록 수정 
															// 4WA 장비대응. Home 동작의 Wait시간 조정 (5초 -> 180초)

//	P_VERSION = _T("DS200-20161010-1320-release2");			// 가공중 Tool에러 화면이 떳을 경우에도 Pruge air off 
// 	P_VERSION = _T("DS200-20161015-1500-release");			//	if( PPAStatus->GetPAStatus()->nRunStatus == 0 || N_BUFFERED_COUNT <= 10 ) //N_BUFFERED_COUNT <= 1) 코드 수정 
// 	P_VERSION = _T("DS200-20161031-test");					// 1. Auto Cal./Tool Teaching/Multi Origin Teaching 중 도어 인터락 Skip 기능 완료 
// 															// 2. 가공 남은 시간이 0으로 변하는 현상 수정. 테스트 해야 함 
// 															// 3. Auto Cal./Tool Teaching/Multi Origin Teaching 측정 파라메타 저장 기능 테스트 완료

// 	P_VERSION = _T("DS200-20161101-1400-release");			// 1. Auto Cal./Tool Teaching/Multi Origin Teaching 중 도어 인터락 Skip 기능 완료 
//	P_VERSION = _T("DS200-20161103-2000-release");			// 1. Auto Cal./Tool Teaching/Multi Origin Teaching 중 도어 인터락 Skip 기능 완료 
															// 2. 가공 남은 시간이 0으로 변하는 현상 수정. 테스트 해야 함 
															// 3. Auto Cal./Tool Teaching/Multi Origin Teaching 측정 파라메타 저장 기능 테스트 완료
															// 4. Auto Teaching Tool Pocket 측정시 각 Point의 Z축 위치 따로 저장 

//	P_VERSION = _T("DS200-20161118-2130-release");			// 1. Auto Cal. 허용 스펙 5um -> 2um
															// 2. 오토켈 작업 순서 "A->B->X->Y->Z"로 수정 
															// 3. 오토켈 수정 위치 따로 관리 (ex> A,B축은 +/-30 A,Y축은 +/-5)

//	P_VERSION = _T("DS200-20161209-1330-release");			// 1. Purge Air On/Off시 복동 솔레노이드 신호 OFF
															// 2. 이어서 실행시 F1000으로 고정되는 현상 수정. doToRun2()에서 Z축 위치 이동할때 F1000 사용

//	P_VERSION = _T("DS200-20170111-1500-release");			// 1. 이어서 실행시 F값 변경되는 현상 수정 
															// 2. Setup -> Teaching -> Option에 Tool Pocket Put Offset 값 추가 

// 	P_VERSION = _T("DS200-20170111-1501-release");			// *1. 5축 동시 가공시, 끊어지는 현상 수정 
															//	=> 연속 버퍼링 300. 버퍼링 최대 10000
															// *2. Tool 사용시간 표시 오류 수정 
															// *3. door open checking 기능 수정 (무한 로그 버그 수정)
															// *4. 한글 메시지 수정 

//	P_VERSION = _T("DS200-20170111-1502-release");			// 1. purge air 항상 온 일 경우, output on/off 현상 수정 
// 	P_VERSION = _T("DS200-20170120-1800-release");			// RB2 작업 중 
															// *1. FileSelect -> Start 했을때, FileOpen 에러 버그 수정 및 Run/Open 소스 정리 (feat. 김권일)
															// *2. Error 로그 따로 관리 (추가 수정 완료)
															// *3. NC File 전체 선택/해제 기능 
															// 4. 일일 사용율 저장 및 화면 표시 기능 (binary 파일 -> text 파일로 변경)
															//	---- commit 
															// *5. 업그레이드 폴더에 모델 이름 추가 "epnc_upgrade_DS200-4WAS"
															// *6. setup->teaching->coordinate의 데이터 수정을 RND 이상 에서 Manager 이상으로 수정 LRESULT CSetupTeachingCoordOffsetDlg::OnNotifyPointDataListBox(WPARAM wparam, LPARAM lparam)
															// *7. DS200-4WAS 모델 추가 
															//	  *> Model Name 부분 디스플레이 추가 
															//    *> Setup 화면 버튼 구성 변경 (모델간 변경)
															//	    - Setup->Option 화면도 수정해야 하지 않을까 ?
															//	  *> nModel 변수 사용하는 코드 모두 찾아서 수정 (EPncM, EPncUI)
															// 8. Main(Operation) 화면에 "Clean" 버튼 추가 
															//	  > pa::CPAMotion::ClearRoom() 함수 수정 
															//	  > clean 버튼 나오도록 수정 완료 
															//	  > dotoRun2() 함수 수정 완료 
															// 9. Multi-Origin 측정 후 결과 자동 저장 
															//	  > case 56950: 완료 
															// 10. Single Abutment 장비 Auto Calibration 기능 추가 
															// ---- commit 
															// 11. DM/DS 장비에 "Clean" 버튼 추가
															// 12. DS200-4WAS 지원 
															//	   > 화면 수정 (setup -> teaching -> coordinate -> auto cal. 화면)
															//	   > auto cal. 기능 => a축 측정 기능 추가 해야 함 
															//	   > ncfile running 기능 수정 
															// ---- commit 
															// *13. NC-File ListBox 확장 기능 
															// *14. Copy to USB 기능  
															// *15. spindle run시 pruge air on 시키는 기능 추가 -> 테스트 중 
															// *16. 프로그램 시작될 때, log/spindle_log/ncfiles 폴더 생성  
															// ---- commit 
															// RB3으로 변경 
															// *17. 가공 남은시간 계산 알고리즘 수정 
															//	   > 수정은 완료. 테스트 해야 함. 테스트 완료 
															// *18. 실행시 File Unselect, 이전에 열였던 파일을 열리지 안도록 
															// *19. Setup->System->Home Offset 버튼을 5Z, 4W 장비만 보이도록, 4WA, 4WAS는 안보이도록 
															// *20. Auto Cal. 중 Z Origin-Offset 기능 수정. (4축 장비의 경우 3->12, 9->6으로) 
															//	   > 수정은 완료. 테스트 해야 함.
															// *21. 제어기 IP 주소 변경 

// 	P_VERSION = _T("DS200-20170217-1700-release");			// 4WAS Model. Single Abutment 오토켈 기능 테스트/디버깅 완료 
// 	P_VERSION = _T("DS200-20170220-1045-release");			// 4WAS Model. Single Abutment 오토켈 기능 테스트/디버깅 완료 

// 	P_VERSION = _T("DS200-20170330-0000-release");			// ChangeIP Dialog 기능 추가. PortNo. PC's IP 변경 기능 추가 
															// ATC Teaching 할 때, 툴 번호가 0이면 툴을 안 잡고 측정하도록 수정 

// 	P_VERSION = _T("DS200-20170331-1500-release");			// - 외부에서 에러 리셋을 했을 경우, 화면 번호가 Error로 남아 있는 현상 수정 
															//   단, 에러난 상태에서 연결했을 경우, 에러 메시지 부분에 쓰레기 데이터 출력됨 
															// - IP 변경 화면에 Port 변경 기능 및 PC의 IP 주소 변경하는 기능도 추가 

// 	P_VERSION = _T("DS200-20170331-1501-release");			// - "OnBnClickedButtonCopyToUsb()" 함수에서 "USB 메모리없음" 메시지 수정  
// 	P_VERSION = _T("DS200-20170401-maxxlink-test");
// 	P_VERSION = _T("DS200-20170414-sorz-test");				// - sorz 명령 추가 
															// 04.14 
															// - move readypos 할 때, ab축 이동하지 않도록 수정 
															// - single 좌표변환시 y축 roundbar position 적용  
// 	P_VERSION = _T("DS200-20170414-sorz-test2");			// - 계산식 수정 
// 	P_VERSION = _T("DS200-20170418-sorz-test");				// - 계산식 수정 
															//   MultiOrigin Offset을 사용해서 걔산하는 부분을 제거. 환봉의 위치 옵셋만 계산 
// 	P_VERSION = _T("DS200-20170424-1440-release");			// - maxxlink test 버전 병합 
															// - 4was 모델의 sorz 명령 추가 버전 병합 

// 	P_VERSION = _T("DS200-20170502-1500");					// - coordinate offset, z-origin-offset, multi-origin-offset 
															// - auto calibration parameter 
															// - atc auto teaching parameter 
															// - multi-origin auto teaching parameter 
															// => 데이터 범위 지정 
															// - setup->teaching->auto teaching 화면에서 "load from file" 했을 때, 화면 업데이트 안되는 현상 수정 
															// - test complete
// 	P_VERSION = _T("DS200-20170427-1340-release");			// - multi origin 환봉 개수에 맞게, checkbox 개수 변경
// 	P_VERSION = _T("20170515-0000-release");				// 1. #261 수정 

// 	P_VERSION = _T("DS-20170519-1800-release");				// 1. #261 수정 
// 	P_VERSION = _T("DS-20170519-1801-release");				// 버전 테스트 용 
// 	P_VERSION = _T("DS-20170613-autoloader-test");				// 버전 테스트 용 
// 	P_VERSION = _T("DS-20170622-autoloader-test");			// 1. 
// 	P_VERSION = _T("DS-20170627-autoloader-test");			// 1. 
//	P_VERSION = _T("DS-20170628-autoloader-test");			// 1. Teaching Point에 Autoloader Unloader 위치 추가 
															// 2. M783, 785, 786 매크로에 Load/Unload 선택 파라메타 추가 
//	P_VERSION = _T("DS-20170701-poweron-test-test");		// 1.

// 	P_VERSION = _T("DS-20170721-poweron-air-limit");		// 1. air limit 시 pause 
															// 2. 5a 모델에서 autoloader scan 동작 수정  
															// 3. 이어서 실행할 라인 범위 확인 

// 	P_VERSION = _T("DS-20170822-1300-test");				// 1. 일정시간 가공이 멈추었을 경우, 에러 처리 (PNC_ERR_ABNORMAL_STOP)
															// 2. 에러가 났을 경우, 제어기 상태 데이터로 로그 기록 

// 	P_VERSION = _T("DS-20170831-1300-test");				// 1. ds200-5z 원점재설정 기능 추가 


//	P_VERSION = _T("PNC-20190401-0001-release");			//

// 	P_VERSION = _T("PNC-20190601-0002-release");
// 
// 	P_VERSION = _T("DS-20200203-0001-release");				// pa::CPAAsyncComm::parsing_rnd_status_data_each_set( char* p, EN_COMMAND cmd ) 함수에서 
// 															// LineNumber에 값을 저장할 때, PA제어기에서 오는 값을 그대로 사용하도록 수정 
// 	P_VERSION = _T("DS-20200203-0001-release");				// PurgeAirHoldTime 파라메타 추가
// 	P_VERSION = _T("DS-20200203-0001-working");				// MultiOrigin AutoTeaching 
// 															// - 동작 파라메터 설정을 AutoCal.과 동일하게 수정 
// 															// PurgeAirHoldTime 파라메타를 RND 모드에서만 수정할 수 있도록 수정 
// 	P_VERSION = _T("DS-20200203-0002-debug");				// UserMode를 USER,MANAGER 만 보이도록 수정 
// 															// Auto Cal.중 케이블 연결 다이얼로그 보이는 상태에서도 제어기 상태 읽는 기능 동작 하도록 수정

// 	P_VERSION = _T("DS-20200203-0002-release");
//	P_VERSION = _T("DS-20200203-0003-test");				// Tool 리턴중 Teaching 화면전환시 Timeout 현상 수정 
															// RND 암호 변경
															// Auto Cal. retry 10회 에러시 예외 
															// Maxxlink 현결시 log 추가 

//	P_VERSION = _T("DS-20200203-0004-test");				// Tool 화에서 동작 중일 경우, Back 버튼 Disable 
//	P_VERSION = _T("DS-20200203-0004-release");				// Tool 화에서 동작 중일 경우, Back 버튼 Disable 
//	P_VERSION = _T("DS-20200203-0005-test");				// SetupDialog 위치 조정 옵셋 적용 
															// - setup_dialog_offset.ini 파일 
															// - [SetupDlg] XOffset=0 YOffset=-17 
//	P_VERSION = _T("DS-20200203-0005-release");				// SetupDialog 위치 조정 옵셋 적용 

//
//	P_VERSION = _T("DS-Upgrade-001");						// Single Abutment 기능 제거 
// 	P_VERSION = _T("DS-Upgrade-002");						// Tool pocket auto teaching 기능 정리 
// 	P_VERSION = _T("DS-Upgrade-003");						// MultiOrigin / Autoloader 기능 정리. MiniDump 기능 추가 
//	P_VERSION = _T("DS-Upgrade-004");						// Long run 중 다운현상 수정. M47 일 때, RESET_LAST_USED_TOOL_CHANGED_LINENO() 한수 실행 
															// Auto tool pocket teaching 종료 후 ready 위치로 이동 


//	VERSION = _T("DS-Upgrade-IR-005");						// Integration - Reverse (Standard) - 005 버전 
// 	P_VERSION = _T("DS-Upgrade-IN-005");					// Integration - Normal (RND) - 005 버전 

// #ifdef _STANDARD_COORD_
// 	P_VERSION = _T("DS-Upgrade-STD-C-006");					// Error Dialog Box 수정 
// #else														// Main 화면의 Manual Oper 버튼 수정 
// 	P_VERSION = _T("DS-Upgrade-RND-C-006");					// Splash 화면 추가 
// #endif 

// #ifdef _STANDARD_COORD_
// 	P_VERSION = _T("DS-Upgrade-STD-Coord-007");					// Error Dialog Box 수정 
// #else															// Main 화면의 Manual Oper 버튼 수정 
// 	P_VERSION = _T("DS-Upgrade-RND-Coord-007");					// Splash 화면 추가 
// #endif 

// #ifdef _STANDARD_COORD_
// 	P_VERSION = _T("DS-Upgrade-STD-Coord-008");					// Setup->Option->M28 파라메타 저장 
// #else														// 
// 	P_VERSION = _T("DS-Upgrade-RND-Coord-008");					// 
// #endif
// #ifdef _STANDARD_COORD_
// 	P_VERSION = _T("DS-Upgrade-STD-Coord-009");					// 0100-21 수정요청 일부 반영 
// #else															// 
// 	P_VERSION = _T("DS-Upgrade-RND-Coord-009");					// 
// #endif

	// Setup -> Atc door open/close 버튼 추가 
	// Login 에서 사용자 선택 방법 -> Combobox에서 Radio 로 변경 
	// Setup -> autloader -> holder 개수를 config 에서 읽도록 변경 
	// Manager mode에서 teaching -> download 버튼 활성 
	// Autoloader rescan 중 에러 발생시, rescan dialog 종료 
	// 멀티 오리진 계산식을 부사장님 정리한 것 사용 
// #ifdef _STANDARD_COORD_
// 	P_VERSION = _T("DS-Upgrade-STD-Coord-010.2");					// 
// #else															// 
// 	P_VERSION = _T("DS-Upgrade-RND-Coord-010.2");					// 
// #endif


// #ifdef _STANDARD_COORD_
// 	P_VERSION = _T("PNCS-230208-001");							// 
// #else														// 
// 	P_VERSION = _T("PNCR-230208-001");							// 
// #endif

//	P_VERSION = _T("PNCx-230208-002");							// 디버그 모드에서 종료시, 에러 메시지 출력 수정 

	P_VERSION = new TCHAR [128];

// 	_stprintf_s(P_VERSION, 128, _T("PNCx-230208-002-d001"));	// min/close 버튼 삭제, file dialog 수정, 
// 	_stprintf_s(P_VERSION, 128, _T("PNCx-230208-003"));			// tool 에러 발생시, setup -> tool 화면으로 자동 전환
																// tool 화면에 tool에러를 timeout 과 short/long등을 따로 표시 
																// tool 에러 클리어, tool 사용시간 리셋 기능 수정 (해당 기능만 수행하도록, 시간 리셋했는데 에러까지 리셋되지 않도록) 

// 	_stprintf_s(P_VERSION, 128, _T("PNCx-230208-004"));			// User mode simple setup screen 
//  _stprintf_s(P_VERSION, 128, _T("PNCx-230208-005"));	
//	_stprintf_s(P_VERSION, 128, _T("PNCx-230208-006"));			// 4AX 모델대응. tool pocket 12개 (4WG 모델과 동일). Model 정보에 splash image 파일 이름 추가 
// 	_stprintf_s(P_VERSION, 128, _T("PNCx-230208-007"));			// Tool Pocket Door에서 Close 센서 제거 대응 수정 
// 	_stprintf_s(P_VERSION, 128, _T("PNCx-230208-008"));			// Tool Pocket Auto Teaching 할 때, Y축 측정 방향에 대한 Option 추가 "Measure_Y_Dir" 추가 
//  _stprintf_s(P_VERSION, 128, _T("PNCx-230208-009"));			// "Measure_Y_Dir" 버그 수정. 0:-방향, 1:+방향으로 고정 
// 	_stprintf_s(P_VERSION, 128, _T("PNCx-230208-011"));			// 이어실행 버그 수정 
// 	_stprintf_s(P_VERSION, 128, _T("PNCx-230208-012"));			// Run -> Pause -> Run 했을 때, 가공 종료 후 Stop 모드로 전환되지 않는 버그 수정  
// 	_stprintf_s(P_VERSION, 128, _T("PNCx-230208-013"));			// 통신이 끊어진 경우, Reset 했을 때 통신을 재연결 기능 추가 
//	_stprintf_s(P_VERSION, 128, _T("PNCx.1.16.1"));				// multi origin ui 업그레이드 완료 

//	_stprintf_s(P_VERSION, 128, _T("PNCx.1.16.2-test-notify-air-alarm"));	// 공압 재충전 알림 메시지 출력. Air Pressure Type 삭제(Single/Dual), bIsPauseAirLimit 삭제 
//	_stprintf_s(P_VERSION, 128, _T("PNCx.1.16.3-work-upgrade-ui"));			// UI 업그레으드 
//	_stprintf_s(P_VERSION, 128, _T("PNCx.1.16.3"));				// UI 업그레으드 
// 	_stprintf_s(P_VERSION, 128, _T("PNCx.1.16.4"));				// TOOL Maximum 시간설정 안되는 버그 수정 
//	_stprintf_s(P_VERSION, 128, _T("PNCx.1.16.5-test"));		// Stream socket 연결할 때, 실패시 retry 기능 추가 


// 	_stprintf_s(P_VERSION, 128, _T("PNCx.1.16.6-zirconia-water"));			// 
// 	_stprintf_s(P_VERSION, 128, _T("PNCx.1.16.6-multiorigin-new-holder"));	// 
// 	_stprintf_s(P_VERSION, 128, _T("PNCx.1.16.6-axsys-flashsave"));			// 
//	_stprintf_s(P_VERSION, 128, _T("PNCx.1.16.6.1-axsys-flashsave"));			// Autoloader manual. step 5번 에러후 다음 명령 안나가도록 수정  
// 	_stprintf_s(P_VERSION, 128, _T("PNCx.1.16.6.2-axsys"));					// Abutment holder. G61/60 적용 방법 수정  
// 	_stprintf_s(P_VERSION, 128, _T("PNCx.1.16.6.3-axsys"));					// Abutment holder. G61/60 적용 방법 수정. Y축 측정시 X-Offset 적용 방법 수정   
// 	_stprintf_s(P_VERSION, 128, _T("PNCx.1.17.0.0-holderinfo-with-teachingparam"));	// multiorigin-info 파일 정보에 teaching param 파일 정보 포함하록 수정 
// 	_stprintf_s(P_VERSION, 128, _T("PNCx.1.17.1.0-add-m28-option"));		// wet/dry/z_wet 을 선택할 수 있도록 
//	_stprintf_s(P_VERSION, 128, _T("PNCx.1.17.2.0-io-scrn-upgrade"));		// io 화면 업그레이트 (문자 크게). 
																			// Holder Type 변경 확인을 ModelID 관계없이, AL_TYPE_DISK일때 모두 적용    
//	_stprintf_s(P_VERSION, 128, _T("PNCx.1.17.3"));							// 배포 
// 	_stprintf_s(P_VERSION, 128, _T("PNCx.1.17.4.0-setup-option-scrn-upgrade"));	// setup -> option 화면 업그레이드 
// 	_stprintf_s(P_VERSION, 128, _T("PNCx.1.17.4.1-setup-option-scrn-upgrade"));	// setup -> option 화면 업그레이드 완료. Demo mode 버튼 추가 완료 
// 	_stprintf_s(P_VERSION, 128, _T("PNCx.1.17.4.2"));						// setup -> option 화면 업그레이드 완료. Demo mode 버튼 추가 완료 
// 	_stprintf_s(P_VERSION, 128, _T("PNCx.1.17.4.3"));						// multi origin 측정시 autoloader에서 Holder 로딩/언로딩 하도록 수정, 수동공급 옵션  
//	_stprintf_s(P_VERSION, 128, _T("PNCx.1.17.4.4"));						// Autoloader 이송속도 개선 중 2013.12.16 으로 검색 
// 	_stprintf_s(P_VERSION, 128, _T("PNCx.1.17.4.5"));						// Autoloader 매뉴얼 화면 수정 
// 	_stprintf_s(P_VERSION, 128, _T("PNCx.1.17.5"));							// UI프로그램에서 B_IS_RUNNING_COMPLETE[]에 접근할수 있도록, PAStatus로 이동 

// 	_stprintf_s(P_VERSION, 128, _T("PNCx.1.17.6.x"));							// M28. Auto select 기능 추가 
// 	_stprintf_s(P_VERSION, 128, _T("PNCx.1.17.7.0-test"));		//-atc-5w"));	// ATC Tool Pocket 5W 추가 
// 	_stprintf_s(P_VERSION, 128, _T("PNCx.1.17.7.1-test"));		//-atc-5w"));	// ATC Tool Pocket 5W 툴 포켓 계산 버그 수정 
// 	_stprintf_s(P_VERSION, 128, _T("PNCx.1.17.7.2-test"));		// AutoCal 중 Z 축 측정 후 B축 Offset 변경 (Stanard)
// 	_stprintf_s(P_VERSION, 128, _T("PNCx.1.17.7"));				// AutoCal 중 Z 축 측정 후 B축 Offset 변경 (Stanard)
// 	_stprintf_s(P_VERSION, 128, _T("PNCx.1.17.8"));				// Autoloader의 block position type 옵션을 model info에 추가 
// 	_stprintf_s(P_VERSION, 128, _T("PNCx.1.17.9"));				// Autoloader GetItem 중 washing 하는 동안 door 열지 않도록 수정 
// 	_stprintf_s(P_VERSION, 128, _T("PNCx.1.18.0.1-test"));		// NC 파일 로딩중 Z축 범위 체크기능 추가 
//	_stprintf_s(P_VERSION, 128, _T("PNCx.1.18.0.2-test"));		// NC 파일 로딩중 Z축 범위 체크기능 추가 -> 조건 추가. G54.1, A/B 수평 위치  
// 	_stprintf_s(P_VERSION, 128, _T("PNCx.1.18.0.3-test"));		// SoftLimit 화면에 들어갈때, 데이터를 없로드 한 후 화면에 표시 
																// Auto Cal. 등 측정에 사용되는 툴 번호는 모든 툴을 사용할 수 있도록 수정 
																// Multi origin subpage가 남는 현상 수정 
																// Option 화면에서 DRY/WET 선택시 Flow sensor option 항목 Show/Hide 
																// NC file 오픈할 때, 에러 발생 라인 번호 및 데이터 범위 표시 
// 	_stprintf_s(P_VERSION, 128, _T("PNCx.1.18.0.4-test"));		// NC file 오픈할 때, Check.ini 파일에 없는 명령이 들어와도 에러 처리  

// 	_stprintf_s(P_VERSION, 128, _T("PNCx.1.18.0.5-test"));		// 이어가공시 S명령이 10개 이상들어올 경우, 이상 동작 수정 
																// 측정용 툴 번호가 8까지 입력되는 현상 수정 (measure_param_etc.ini 파일도 수정 필요) 
																// power on test 에서 cleaning timeout 기능 삭제 
//  	_stprintf_s(P_VERSION, 128, _T("PNCx.1.18.0"));				// 보전명 변경. 5W Tool pocket 툴 개수 추가 (GetToolNum() 함수 수정)  

// 	_stprintf_s(P_VERSION, 128, _T("PNCx.1.18.1"));				// NC 파일 Check 기능에 버그가 있어, NC Check Config 파일에 등록되지 않은 명령은 에러 처리하지 않는다 
// 	_stprintf_s(P_VERSION, 128, _T("PNCx.1.18.2"));				// User mode에서 Autocal 일 경우, AutoCal_RotateAxis 반전 시키는 기능 누락된 것 수정(추가) 
// 	_stprintf_s(P_VERSION, 128, _T("PNCx.1.18.0.2-test"));		// NC 파일 로딩중 Z축 범위 체크기능 추가 -> 조건 추가. G54.1, A/B 수평 위치  
// 	_stprintf_s(P_VERSION, 128, _T("PNCx.1.19.0.1-5zp-test"));	// 
// 	_stprintf_s(P_VERSION, 128, _T("PNCx.1.19.0.2-5zp-test"));	// 
//	_stprintf_s(P_VERSION, 128, _T("PNCx.1.19.0.3-5zp-test"));	// checkAutoloaderSansor() 함수 주석 처리 -> 삭제 
// 	_stprintf_s(P_VERSION, 128, _T("PNCx.1.19.0.4-5zp-test"));	// autoloader hand의 holder 감지 센서 사용하도록 수정 (센서 교체) 
// 	_stprintf_s(P_VERSION, 128, _T("PNCx.1.19.0.5-5zp-test"));	// 가공 완료후에도 Washing 동작 하도록 수정 (BOOL pa::CPThread::doItemUnloading5ZP(BOOL bResetStep) 함수) 
//	_stprintf_s(P_VERSION, 128, _T("PNCx.1.19.0.6-5zp-test"));	// Main화면의 ReturnItem 버튼에서 이전 버전의 ReturnItem() 함수 사용하는 것을 ReturnItem5ZP() 사용하도록 수정 
// 	_stprintf_s(P_VERSION, 128, _T("PNCx.1.19.0.7-5zp-test"));	// 이어 실행시 Standard/RND 좌표계 동작 구분, Barcode not init 에러 추가  
//	_stprintf_s(P_VERSION, 128, _T("PNCx.1.19.0.8-5zp-test"));	// Main 화면의 ReturnItem 버튼으로 동작 할 때, XY축 회피 (A축이 180도 일때, 0도로 이동하면서 충돌)  
// 	_stprintf_s(P_VERSION, 128, _T("PNCx.1.19.0.9-5zp-test"));	// Ready pos. 버튼 동작 수정. B축은 0위치로 회피 
// 	_stprintf_s(P_VERSION, 128, _T("PNCx.1.19.0.10-5zp-test"));	// Autoloader Init 버튼 추가. 이어실행 기능 보완 (GetItem()을 ToRun()에서 실행하도록 수정) 

// 	_stprintf_s(P_VERSION, 128, _T("PNCx.1.19.0.11-5zp-test"));	// ReturnItem5ZP 동작중 AB축 회피 기능 추가 (기존 Z->XY 에서 Z->AB->XY->AB로 수정) 
																// doMovePosition() 함수에서 MDA() 매크로 실행 후 Sleep() 추가 

// 	_stprintf_s(P_VERSION, 128, _T("PNCx.1.19.0.12-5zp-test"));	// MoveReadyPosition() 함수에 로그 추가 
// 	_stprintf_s(P_VERSION, 128, _T("PNCx.1.19.0.13-5zp-test"));	// Autoloader hand의 block 감지 센서 반전 
// 	_stprintf_s(P_VERSION, 128, _T("PNCx.1.19.0.14-5zp-test"));	// Autoloader 매뉴얼 화면 수정 및 long run 테스트 기능 추가 
// 	_stprintf_s(P_VERSION, 128, _T("PNCx.1.19.0.15-5zp-test"));	// Autoloader Hand의 Holder 감지 센서 데이터 반전  (// 2025.03.24 ) 

// 	_stprintf_s(P_VERSION, 128, _T("PNCx-5ZP.1.20.0"));		// 20250402 - 전시회 요청 작업 
														// - SoftLimit 화면에 C축 까지 표시 
														// - Autoloader 매뉴얼 화면에 버튼 추가 
														// - Auto Cal. 동작전에 G54 A0 B0 이동 후 확인 메시지 

// 	_stprintf_s(P_VERSION, 128, _T("PNCx-5ZP.1.20.2"));		// 20250402 - 전시회 요청 작업
															//	- Autoloader Init Pos 기능 수정 (CMD_CLMAL 매크로 사용) 

// 	_stprintf_s(P_VERSION, 128, _T("PNCx-5ZP.1.20.3"));		// 20250402 - 전시회 요청 작업
															//	- Auto Cal. 중 G54 A0 B0 이동 후 메시지 나오지 않는 현상 수정 

	_stprintf_s(P_VERSION, 128, _T("PNCx-5ZP.1.20.4"));		// Autoloader 테스트 화면 수정 (크게) 
															// Autoloader로 holder를 GET할 때, 들고 나온 후 Grip 하도록 수정 



#ifdef _STANDARD_COORD_ 
	P_VERSION[3] = _T('S');
#else 
	P_VERSION[3] = _T('R');
#endif 

	if( isRunningProgram() ) {
		// TODO: is this fine to do?
		HANDLE hEvent_ = OpenEvent( EVENT_ALL_ACCESS, FALSE, _T("EVT_EPNCUI") );
		if( hEvent_ != NULL ) {
			SetEvent( hEvent_ );
		}

		Sleep(1000);

		AfxMessageBox( _T("EPncUI is already running..."), MB_OK|MB_ICONINFORMATION );

		CloseHandle( hEvent_ );

		return FALSE;
	}

	pa::MODEL_INFO.Load();
	LoadPW();

	// Splash Dialog / Thread 초기화 
	CSplashDlg::STR_MODEL_NAME.Format(_T("%s"),	pa::MODEL_INFO.GetDisplayModelName());
	CSplashDlg::STR_SPLASH_IMAGE_FILENAME.Format(_T("%s"), pa::MODEL_INFO.GetSplashDisplayImageFilename());
	CSplashDlgThread::GetInstance();

	bNoNeedEnterPassword_ = FALSE;

// 	hJogMode_ = KB_JOG_MODE_NONE;
	hKeyboardMgeReceiveWnd_ = NULL;

// 	CEPncUIDlg dlg;
	CEPncUIDlg2 dlg;
	m_pMainWnd = &dlg;
	INT_PTR nResponse = dlg.DoModal();
	if (nResponse == IDOK)
	{
		// TODO: 여기에 [확인]을 클릭하여 대화 상자가 없어질 때 처리할
		//  코드를 배치합니다.
	}

	// 대화 상자가 닫혔으므로 응용 프로그램의 메시지 펌프를 시작하지 않고  응용 프로그램을 끝낼 수 있도록 FALSE를
	// 반환합니다.
	return FALSE;
}

BOOL CEPncUIApp::MotionDone(int macro_no, BOOL checking_motor_stop)
{
// 	BOOL b = (pa::PPAStatus->GetPAStatus()->B_IS_RUNNING_COMPLETE[macro_no] == TRUE) ? FALSE : TRUE;
// 	
// 	TRACE(_T("%d is %d\n"), macro_no, b);
// 
// 	if (checking_motor_stop) {
// 		b &= IsMotorStop();
// 	}
// 
// 	return TRUE;
	
	if (pa::PPAStatus->GetPAStatus()->B_IS_RUNNING_COMPLETE[macro_no]) return FALSE; 
	if (checking_motor_stop && (IsMotorStop() == FALSE)) { return FALSE; }
	return TRUE;
}

BOOL CEPncUIApp::MotionDone( BOOL checkingMotorStop )
{
	BOOL b = (BOOL)( pa::PPAStatus->GetPAStatus()->nRunStatus == pa::PA_RUN_STATUS_IDLE );

	if( checkingMotorStop )
	{
		b &= IsMotorStop();
	}

	return b;
}

BOOL CEPncUIApp::IsManualMoving()
{
	return pa::PPAStatus->GetThreadState()->IsManualMoving();
}

BOOL CEPncUIApp::IsMotorStop()
{
// 	BOOL b = TRUE;
// 
// 	for( int i = 0; i<pa::PSWConfig->GetConfigData()->nNumAxis; i++ )
// 	{
// 		if( fabs(pa::PPAStatus->GetPAStatus()->fVelocity[i]) > 0.2 )		// > 0.05
// 		{
// 			b = FALSE;
// 			break;
// 		}
// 	}
// 	if( b && pa::PAutoLoader->IsUsingAutoLoader() ) {
// 		// autolaoder 축의 모터 상태를 확인 한다 
// 	}
// 
// 	return b;

	BOOL bRet = (pa::PPAStatus->GetPAStatus()->nMotorMovingFlag == 0 && 
				 pa::PPAStatus->GetPAStatus()->nMotorMovingFlagAutoloader == 0) ? TRUE : FALSE;

	return bRet;
}
 
int CEPncUIApp::ExitInstance()
{
	delete [] P_VERSION;
	P_VERSION = NULL;

	return CWinApp::ExitInstance();
}

//////////////////////////////////////////////////////////////////////////
// Keyboard를 이용한 jog 이동 기능을 이 곳에 구현한다  
//////////////////////////////////////////////////////////////////////////
/*
	left	: 37	X+
	right	: 39	X-
	up 		: 38	Y-
	down	: 40	Y+
	pageup 	: 33	Z-
	pagedown: 34	Z+

	<		: 188	A+
	>		: 190	A-
	P		: 79	B+
	L		: 76	B-

	+ 		: 187	JOG/SPD+
	- 		: 189	JOG/SPD-
*/

BOOL CEPncUIApp::PreTranslateMessage(MSG* pMsg)
{
	CString strTrace;
	BOOL	process = FALSE;

	/*
	if( hJogMode_ != KB_JOG_MODE_NONE ) 
	{
		if( hJogMode_ == KB_JOG_MODE_XYS ) 
		{
			//////////////////////////////////////////////////////////////////////////
			// XY-Stage의 Jog 기능. GetKeyState 함수를 사용해서 특수키 상태를 읽을 수 있다
			UINT virtualKeyCode = pMsg->wParam;
			BOOL pressShiftKey = (BOOL)(GetAsyncKeyState( VK_LSHIFT ) != 0);	// LSHIFT 키 상태 조회  
			BOOL bStep = pressShiftKey;

			if( pMsg->message == WM_KEYDOWN ) 
			{
				strTrace.Format( _T("KEY CODE: %d\n"), virtualKeyCode );

				switch( virtualKeyCode )
				{
				case 37:	// X+
					startJog( pmac::AXIS_X, bStep, TRUE  ); process = TRUE; break;
				case 39:	// X-
					startJog( pmac::AXIS_X, bStep, FALSE ); process = TRUE; break;
				case 38:	// Y+
					startJog( pmac::AXIS_Y, bStep, TRUE  ); process = TRUE; break;
				case 40:	// Y-
					startJog( pmac::AXIS_Y, bStep, FALSE ); process = TRUE; break;
				case 33:	// Z-
					startJog( pmac::AXIS_Z, bStep, TRUE  ); process = TRUE; break;
				case 34:	// Z+
					startJog( pmac::AXIS_Z, bStep, FALSE ); process = TRUE; break;
				case 188:	// A+
					startJog( pmac::AXIS_A, bStep, TRUE  ); process = TRUE; break;
				case 190:	// A-
					startJog( pmac::AXIS_A, bStep, FALSE ); process = TRUE; break;
				case 79:	// B+
					startJog( pmac::AXIS_B, bStep, TRUE  ); process = TRUE; break;
				case 76:	// B-
					startJog( pmac::AXIS_B, bStep, FALSE ); process = TRUE; break;

				case 187:	// Jog Spd+
					setMotorOverride( pmac::PState->GetPmacState()->nMotorOverride + 5 ); process = TRUE; break;
				case 189:	// Jog Spd-
					setMotorOverride( pmac::PState->GetPmacState()->nMotorOverride - 5 ); process = TRUE; break;
				}
				strTrace.Format(_T("VIRTUAL KEY : %d\n", virtualKeyCode ));
				TRACE( strTrace );
			}
			else if( pMsg->message == WM_KEYUP ) 
			{
				switch( virtualKeyCode )
				{
				case 37:	// X+
				case 39:	// X-
					stopJog( pmac::AXIS_X ); process = TRUE; break;
				case 38:	// Y-
				case 40:	// Y+
					stopJog( pmac::AXIS_Y ); process = TRUE; break;
				case 33:	// Z-
				case 34:	// Z+
					stopJog( pmac::AXIS_Z ); process = TRUE; break;
				case 188:	// A+
				case 190:	// A-
					stopJog( pmac::AXIS_A ); process = TRUE; break;
				case 79:	// B+
				case 76:	// B-
					stopJog( pmac::AXIS_B ); process = TRUE; break;
				}
			}
			//////////////////////////////////////////////////////////////////////////
		}
		else if( hJogMode_ == KB_JOG_MODE_AL )
		{
			UINT virtualKeyCode = pMsg->wParam;
			BOOL pressShiftKey = (BOOL)(GetAsyncKeyState( VK_LSHIFT ) != 0);	// LSHIFT 키 상태 조회  
			BOOL bStep = pressShiftKey;
			//////////////////////////////////////////////////////////////////////////
			// AutoLoader의 Jog 기능 
			if( pMsg->message == WM_KEYDOWN ) 
			{
				switch( virtualKeyCode )
				{
				case 33:	// Z-
					startJog( (pmac::EN_AXIS)5, bStep, TRUE  ); process = TRUE; break;
				case 34:	// Z+
					startJog( (pmac::EN_AXIS)5, bStep, FALSE ); process = TRUE; break;

				case 187:	// Jog Spd+
					setMotorOverride( pmac::PState->GetPmacState()->nMotorOverride + 5 ); process = TRUE; break;
				case 189:	// Jog Spd-
					setMotorOverride( pmac::PState->GetPmacState()->nMotorOverride - 5 ); process = TRUE; break;
				}
			}
			else if( pMsg->message == WM_KEYUP ) 
			{
				switch( virtualKeyCode )
				{
				case 33:	// Z-
				case 34:	// Z-
					stopJog( (pmac::EN_AXIS)5 ); process = TRUE; break;
				}
			}
			//////////////////////////////////////////////////////////////////////////
		}
	}
	*/

	if( hKeyboardMgeReceiveWnd_ != NULL && ( pMsg->message == WM_KEYDOWN || pMsg->message == WM_KEYUP ) )
	{
		LRESULT lr = ::SendMessage( hKeyboardMgeReceiveWnd_, WM_HCCHA_KEY_MSG, (WPARAM)pMsg, (LPARAM)0 );

		process = (lr == 0) ? FALSE : TRUE;
	}

//	return CWinApp::PreTranslateMessage(pMsg);
	BOOL bRet = TRUE;
	if( !process ) {
		bRet = CWinApp::PreTranslateMessage(pMsg);
	}
	return bRet;
}

void CEPncUIApp::MsgPump()
{
	MSG msg;

	if( PeekMessage( &msg, NULL, 0, 0, PM_REMOVE ) ) 
	{
		if( msg.message == WM_QUIT )
		{
			PostQuitMessage( 0 );
			return ;
		}
		TranslateMessage( &msg );
		DispatchMessage( &msg );
	}
}

void CEPncUIApp::LoadPW()
{
	CCEIniFile	hIniFile;
	CString		strTemp;

	hIniFile.Open( INI_PW_PATH );

	hIniFile.GetValue( _T("PW"), _T("MGR"), &strTemp );
	pa::STR_USER_MODE_PW[pa::USER_MODE_MGR] = strTemp;

	hIniFile.Close();
}

void CEPncUIApp::SavePW( pa::EN_USER_MODE hUserMode, CString strPW )
{
	CCEIniFile	hIniFile;
	CString		strTemp;

	hIniFile.Open( INI_PW_PATH );

	switch( hUserMode )
	{
	case pa::USER_MODE_USR:
		break;
	case pa::USER_MODE_MGR:
		hIniFile.SetValue( _T("PW"), _T("MGR"), strPW );
		break;
	case pa::USER_MODE_RND:
		break;
	}

	hIniFile.Close();
}

BOOL CEPncUIApp::isRunningProgram( void )
{
	BOOL	bRtValue= FALSE;
	HANDLE	hMutex	= ::OpenMutex( MUTEX_ALL_ACCESS, FALSE, _T("Robots and Design : EPncUI") );

	if( hMutex != NULL ) { bRtValue = TRUE; }
	else 
	{
		int		nCount = 0;
		while( hMutex == NULL && nCount < 5 )
		{
			hMutex = ::CreateMutex( NULL, FALSE, _T("Robots and Design : EPncUI") );
			nCount++;
		}
		if( hMutex == NULL ) bRtValue = TRUE;
	}

	return bRtValue;
}

// 현재 선택된 M28 타입을 리턴한다 
pa::SModelInfo2::EN_M28_TYPE CEPncUIApp::GetSelectedM28Type()
{
	pa::SModelInfo2::EN_M28_TYPE hM28Type = pa::SModelInfo2::M28_TYPE_SELECT;

	switch (pa::MODEL_INFO.GetM28Type())
	{
	case pa::SModelInfo2::M28_TYPE_WET: 
		hM28Type = pa::SModelInfo2::M28_TYPE_WET; 
		break; 
	case pa::SModelInfo2::M28_TYPE_DRY: 
		hM28Type = pa::SModelInfo2::M28_TYPE_DRY; 
		break; 
	case pa::SModelInfo2::M28_TYPE_Z_WET: 
		hM28Type = pa::SModelInfo2::M28_TYPE_Z_WET; 
		break;
	case pa::SModelInfo2::M28_TYPE_SELECT: 
		hM28Type = (pa::SModelInfo2::EN_M28_TYPE)pa::PSWConfig->GetConfigData()->nSelectM28Operation;
		break; 
	}

	return hM28Type;
}


/* Copyright (C) 2005-2019, UNIGINE. All rights reserved.
 *
 * This file is a part of the UNIGINE 2.9 SDK.
 *
 * Your use and / or redistribution of this software in source and / or
 * binary form, with or without modification, is subject to: (i) your
 * ongoing acceptance of and compliance with the terms and conditions of
 * the UNIGINE License Agreement; and (ii) your inclusion of this notice
 * in any version of this software that you use or redistribute.
 * A copy of the UNIGINE License Agreement is available by contacting
 * UNIGINE. at http://unigine.com/
 */


#ifndef __APP_WORLD_LOGIC_H__
#define __APP_WORLD_LOGIC_H__

#define _WINSOCKAPI_
#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <UnigineLogic.h>
#include <UnigineStreams.h>
#include <UniginePhysics.h>
#include <UnigineApp.h>
#include <UnigineControls.h>
#include <UnigineGui.h>
#include <UnigineInput.h>
#include <UnigineString.h>
#include <fstream>
#include "SerialPort_asio.h"
#include "data.h"
#include "FourthSerialPort.h"
#include "ThirdSerialPort.h"
#include "Chat.h"
#include "Gui_setting.h"
#include "BasicTraining.h"
#include "LanJian07Shoot.h"

#include <windows.h>
#include <tchar.h>//_T()函数

using namespace std;
using namespace Unigine;

class AppWorldLogic : public Unigine::WorldLogic
{

public:
	AppWorldLogic();
	virtual ~AppWorldLogic();

	virtual int init();

	virtual int update();
	virtual int render();
	virtual int flush();

	virtual int shutdown();
	virtual int destroy();

	virtual int save(const Unigine::StreamPtr &stream);
	virtual int restore(const Unigine::StreamPtr &stream);

public:
	//联网通信
	CChat pChat;
	char szBuffer[256];						//发送数据缓存区
	unsigned short sListeningPort = 5000;     //绑定端口 
	unsigned short sDestPort = 5000;       //目标端口

	//读取串口数据

	CThirdSerialPort *m_pSerialPort;
	CFourthSerialPort *m_pFourthSerialPort;
	int zijian_state = 0;
	int gongzuo_state = 0;
	int zuo_state = 0;
	int you_state = 0;
	int queding_state = 0;
	int shichang_state = 0;
	int fashe_state = 0;
	int hongwai_state = 0;

	void GetDeviceState();
	int iMissileShooted = 0;
	float yaw_speed = 0.0;
	float pitch_speed = 0.0;
	void GetAimLineAngle();
	int second_serialNo = 9;
	int adjust_dir_no = 6;

	//创建显示成绩的界面
	GuiPtr basuic_gui;
	WidgetVBoxPtr BasicVbox;
	WidgetLabelPtr Initial_aiming_position_lab, deviation_correction_lab, Tracking_smoothness_lab, HitTarget_location_lab;
	WidgetLabelPtr Basic_results_lab, Show_GyroInfo_lab;
	bool bShootResultShowed = false;
	void CreateWidgetCtrl();
	void ShowShootResult();
	int GetComList_Reg();

	void initBasicTrainUI();
	void updateBasicTrainUI(bool yincang);

	char* UnicodeToUtf8(const wchar_t* unicode);
	unsigned char shootflag;
	//新增
	void TriggerSmoke();
	//运动目标开始运动时间
	double start_move_time = 0;
	double retrun_ui_time = 0.0;

	//根据GUI设置初始化技能训练场景
	Gui_setting gui_setting;
	Start_Menu _StartMenu;
	int bIsGameSetted = 0;

	//基础训练实例
	BasicTraining basicTraining;
	//是否进行基础训练
	int basic_state = 0;

	//技能训练实例
	LanJian07Shoot lanjian07shoot;
	//是否进行技能训练
	int skill_training = 0;
	//鼠标控制
	bool mouse_state = false;
	bool isShowGryoInfo = false;
	//射手开始按下发射键的时间
	float fire_start_time = 0;

	//显示导弹飞行时间的label  
	WidgetLabelPtr missile_fly_time_label;

	//容纳控件的容器 
	WidgetVBoxPtr ui_vbox;
	//提示该模式使用方式
	WidgetLabelPtr usage_label;
 


};

#endif // __APP_WORLD_LOGIC_H__

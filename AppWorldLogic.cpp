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


#include "AppWorldLogic.h"
 // 全局/类成员声明发烟器串口对象

// World logic, it takes effect only when the world is loaded.
// These methods are called right after corresponding world script's (UnigineScript) methods.
//CThirdSerialPort g_SmokeSerialPort;
AppWorldLogic::AppWorldLogic()
{
}

AppWorldLogic::~AppWorldLogic()
{
}

int AppWorldLogic::init()
{
	// Write here code to be called on world initialization: initialize resources for your world scene during the world start.
	_StartMenu.StartMenu_Init();

	m_pSerialPort = new CThirdSerialPort;

	
	
	/* 打开文件用于读写 */
	int fisrt_serialNo = 1;
	ifstream inFile("ParaSetting.json", ios::in | ios::binary);
	if (!inFile) {
		Log::message("Error\n");
		return 0;
	}
	inFile.getline(szDestHost, 30);
	fisrt_serialNo = atoi(szDestHost);
	inFile.getline(szDestHost, 30);
	second_serialNo = atoi(szDestHost);
	inFile.getline(szDestHost, 30);
	adjust_dir_no = atoi(szDestHost);
	inFile.getline(szDestHost, 30);
	inFile.close();

	bool bInitSuccess = m_pSerialPort->InitPort(fisrt_serialNo, CBR_115200, 'n', 8, 1, EV_RXCHAR);//陀螺

	if (!bInitSuccess)
		Log::message("接收陀螺数据COM1初始化失败\n");
	else
	{
		m_pSerialPort->OpenListenThread();
		m_pSerialPort->SetAngleZero();
		Log::message("接收陀螺数据COM1初始化成功\n");
	}
	
	//second_serialNo = GetComList_Reg();//通过注册表查找活动串口号
	m_pFourthSerialPort = new CFourthSerialPort;
#if DEBUG
	//second_serialNo = 3;

#endif // DEBUG


	bInitSuccess = m_pFourthSerialPort->InitPort(second_serialNo, CBR_115200, 'n', 8, 1, EV_RXCHAR);//击发开关等
	if (!bInitSuccess)
		Log::message("接收操作数据串口%d初始化失败!\n", second_serialNo);
	else
	{
		bool flag = m_pFourthSerialPort->OpenListenThread();
		if(flag)
			Log::message("接收操作数据COM%d监听成功\n", second_serialNo);
		else
			Log::message("接收操作数据COM%d监听失败\n", second_serialNo);
	}
	


	//连接另一台主机
//	if (pChat.Init())
//		pChat.Listen(sListeningPort);
//	else
//		Log::message(sListeningPort + String::unicodeToUtf8(L"未连接成功!"));

	basuic_gui = Gui::get();

	String str_info = UnicodeToUtf8(L"场景正在初始化，请保持系统不动!");
	Show_GyroInfo_lab = WidgetLabel::create(basuic_gui, str_info);
	Show_GyroInfo_lab->setPosition(300, 350);
	Show_GyroInfo_lab->setFontColor(vec4(1.0, 0.0, 0.0, 1.0));
	Show_GyroInfo_lab->setFontSize(24);
	basuic_gui->addChild(Show_GyroInfo_lab->getWidget(), Gui::ALIGN_OVERLAP | Gui::ALIGN_BACKGROUND | Gui::ALIGN_EXPAND);
	Show_GyroInfo_lab->setHidden(1);
	isShowGryoInfo = false;



	extern_finded_zero = 0;
	return 1;
}


//新增

////////////////////////////////////////////////////////////////////////////////
// start of the main loop
////////////////////////////////////////////////////////////////////////////////
int AppWorldLogic::update()
{
	// Write here code to be called before updating each render frame: specify all graphics-related functions you want to be called every frame while your application executes.
	float ifps = Game::get()->getIFps();

	if (App::get()->getKeyState('q'))
	{
		iStartTrainNo = 0;
		//Log::message("Start_Index=%d\n", _StartMenu.Start_Index);
		if (_StartMenu.Start_Index == 0)
		{
			basicTraining.shutdown();
			lanjian07shoot.closeCursor();
		}
		else 
		{
			lanjian07shoot.closeCursor();
		}
		basicTraining.move_ok = false;//方块停止移动

		if (extern_SetWorldMod == 1) {
			lanjian07shoot.ShiChang_RESTORE();
			lanjian07shoot.closeCursor();
			// 🔧 修复: 退出技能训练时停止天气音效
			gui_setting.stopWeatherSounds();
		}
			

		iShoot_missile_num = 2;
		extern_get_stat_index = 0;//这是检测是否在gui中的变量   再按ok后变为1
extern_show_result_text = false;

		_StartMenu.Restart();
		if (user_type == 1 && extern_SetWorldMod == 1)
			iSendDataNo = 6;
		gui_setting.RestoreTargetName();

		bBasicHbox_flag_extern = false;//07E初始化
	}

	if (Input::get()->isKeyDown(Input::KEY_F9))
	{
		m_pSerialPort->SetAngleZero();
	}

	GetDeviceState();
	GetAimLineAngle();
	extern_finded_zero = 1;
	if (App::get()->getKeyState('f'))
	{
		Log::message("🔑 F键按下前的状态: fashe_state=%d, gongzuo_state=%d, iMissileShooted=%d\n",
			fashe_state, gongzuo_state, iMissileShooted);
		m_pFourthSerialPort->fashe_state = 1;
		fashe_state = 1;  // 🔧 修复：同时设置本地的fashe_state
		gongzuo_state = 1;
		iMissileShooted = 0;
		Log::message("✅ F键按下(第164行): 已设置发射标志 (fashe_state=1, gongzuo_state=1, iMissileShooted=0)\n");
		App::get()->clearKeyState('f');
	}
	//开始总循环
	if (extern_get_stat_index == 0)//按Q键后
	{
		extern_test_state = 0;
		skill_training = 0;
		//限制鼠标移动
		ControlsApp::get()->setMouseEnabled(0);
		//限制d鼠标进入
		mouse_state = true;
		Gui::get()->setMouseEnabled(1);

		//基础训练界面更新
		updateBasicTrainUI(1);
	}
	else
	{
		//基础训练界面更新
		updateBasicTrainUI(extern_SetWorldMod);
		Log::message("update(): extern_SetWorldMod=%d, user_type=%d\n", extern_SetWorldMod, user_type);
		//基础训练
		if (extern_SetWorldMod == 0)
		{

			if (extern_test_state < 1)
			{
				extern_test_state = 1;
				basicTraining.init();
				CreateWidgetCtrl();

				initBasicTrainUI();
				//Log::message("This world basic init! %\n");
			}
			else
			{
				if (extern_finded_zero == 1)
				{
					if (iMissileShooted == 0 && m_pFourthSerialPort->fashe_state == 1 && gongzuo_state == 1)
					//if (iMissileShooted == 0 &&  fashe_state == 1 && gongzuo_state == 1)
					{
						fashe_state = 1;
						iMissileShooted = 1;
						basicTraining.update(extern_Target_path, extern_basicTrain_TargetSpeed, fashe_state, yaw_speed, pitch_speed);
					}
					else
					{
						fashe_state = 0;
						iMissileShooted = 0;
						basicTraining.update(extern_Target_path, extern_basicTrain_TargetSpeed, fashe_state, yaw_speed, pitch_speed);
					}
				}
			}


		}
		else//技能训练
		{
			if (iStartTrainNo == 0)
			{
				_StartMenu.button_file_clicked();
				iStartTrainNo = 1;
			}

			if (skill_training == 0)
			{
				//地形，天气，目标类型，雾，白天黑夜，温度，距离，速度	
				skill_training = 1;
				if (extern_Target_speed > 0)
					extern_target_move = 1;
				else
					extern_target_move = 0;
				//设置目标
				gui_setting.Gui_set_init(extern_Terrain, extern_Weather, extern_Target_type, extern_Wu, extern_Firing_mode, extern_Wendu, extern_Target_distance, extern_Target_speed);
				//07的初始化函数
				lanjian07shoot.init(extern_Target_type, extern_Terrain, 2000);
				

				CreateWidgetCtrl();
				start_move_time = Game::get()->getTime();
			}
			else
			{
				if (extern_finded_zero == 0)
				{
					tank_restart_time = Game::get()->getTime();
					if (Show_GyroInfo_lab->isHidden())
						Show_GyroInfo_lab->setHidden(0);
				}

				if (start_move_time + 2 > Game::get()->getTime())
				{
					tank_restart_time = Game::get()->getTime();
				}
				else
				{
					gui_setting.update(ifps, extern_target_move, extern_Target_type, extern_Target_speed/ ex_fTargetMoveSpeed, extern_wu_para1, extern_wu_para2);//目标的旋转函数

					if (extern_finded_zero == 1)
					{
						// 🔧 修复：添加调试日志,追踪发射判断条件
						Log::message("🔍 发射判断: iMissileShooted=%d, fashe_state=%d, gongzuo_state=%d\n",
							iMissileShooted, fashe_state, gongzuo_state);

						//if (iMissileShooted == 0 && m_pFourthSerialPort->fashe_state == 1 && gongzuo_state == 1)
						if (iMissileShooted == 0 && fashe_state == 1 && gongzuo_state == 1)
						{
							// 🔧 修复: 发射后立即重置fashe_state,避免连续发射
							fashe_state = 0;  // 发射后重置,需要再次按F键才能发射
							iMissileShooted = 1;
							Log::message("🚀 发射条件满足! 调用 lanjian07shoot.update(fashe_state=1), 然后重置fashe_state=0\n");
							lanjian07shoot.update(ifps, 1, yaw_speed, pitch_speed, zijian_state, gongzuo_state, zuo_state, you_state, queding_state, shichang_state, hongwai_state);
						}
						else
						{
							//fashe_state = 0;
							iMissileShooted = 0;
							lanjian07shoot.update(ifps, fashe_state, yaw_speed, pitch_speed, zijian_state, gongzuo_state, zuo_state, you_state, queding_state, shichang_state, hongwai_state);
						}
						//Log::message("fashe=%d,yaw=%f,pitch=%f\n", fashe_state, yaw_speed, pitch_speed);
					}
				}
			}
		}
		//显示射击成绩
		ShowShootResult();
		//Log::message("zijian=%d,xuandan=%d,yeshi=%d,fashe=%d,yaw=%f,pitch=%f\n", zijian_state, xuandan_state, yeshi_state, fashe_state, yaw_speed, pitch_speed);

		// 🔧 简化修复: 只要检测到Node_Restore_State执行(failure_stat被重置为false),就重置iMissileShooted
		static bool last_failure_stat = true;
		if (lanjian07shoot.failure_stat == false && last_failure_stat == true)
		{
			// failure_stat从true变为false,说明Node_Restore_State刚刚执行
			iMissileShooted = 0;
			//gongzuo_state = 0; // 🔧 注释掉：脱靶后不重置gongzuo_state，保持工作状态
			Log::message("✅ 检测到Node_Restore_State执行,重置iMissileShooted=0\n");
		}
		last_failure_stat = lanjian07shoot.failure_stat;
	}

	if (extern_show_result_text &&  Game::get()->getTime() - retrun_ui_time > 3.0 && user_type > 0)
	{
		bIsGameSetted = 0;
		iStartTrainNo = 0;

		if (_StartMenu.Start_Index == 0)
		{
			basicTraining.shutdown();
			lanjian07shoot.closeCursor();
		}
		else
			lanjian07shoot.closeCursor();
		iShoot_missile_num++;
		extern_show_result_text = false;
		extern_get_stat_index = 0;//这是检测是否在gui中的变量   再按ok后变为1
		_StartMenu.Restart();
	}

	if (App::get()->getKeyState('f'))
	{
		m_pFourthSerialPort->fashe_state = 1;
		fashe_state = 1;  // 🔧 修复：同时设置本地的fashe_state
		gongzuo_state = 1;
		iMissileShooted = 0;
		Log::message("✅ F键按下: 已设置发射标志 (fashe_state=1, gongzuo_state=1, iMissileShooted=0)\n");
		App::get()->clearKeyState('f');
	}
	// 只在技能训练模式下调用
	if (extern_SetWorldMod == 1) {
		lanjian07shoot.sheshou_cam(ifps);//键盘控制射手相机
	}

	if (net_operate_no > 0)
	{
		if (user_type == 1)
		{
			switch (iSendDataNo)
			{
			case 1:
				if (iReceiveDataNo_server != 2)
				{
					sprintf_s(szBuffer, "s,2");//服务器端发出是否联网训练命令2-联网 1-单机
					pChat.SendMsg(szBuffer, strlen(szBuffer), inet_addr(szDestHost), sDestPort);
					Sleep(1000);
				}
				else
				{
					iSendDataNo = 0;
					iReceiveDataNo_server = 0;

					Log::message("ok12\n");
				}

				break;
			case 3:
				if (iReceiveDataNo_server != 3)
				{
					sprintf_s(szBuffer, "s,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%f,%d,%d,%f,%d,%d", iSendDataNo, extern_SetWorldMod, extern_train_time, extern_Firing_mode,
						extern_Terrain, extern_Weather, extern_Wu, extern_Wendu, extern_Target_type, extern_altitude, extern_wind_speed, extern_wind_direction,
						extern_Target_mode, extern_Target_speed, extern_dir_rand, extern_Target_distance);
					pChat.SendMsg(szBuffer, strlen(szBuffer), inet_addr(szDestHost), sDestPort);
				}
				else
				{
					iSendDataNo = 0;
					iReceiveDataNo_server = 0;
					Log::message("ok3\n");
				}
				break;
			case 4:
				if (iReceiveDataNo_server != 6)
				{
					sprintf_s(szBuffer, "s,6,1");
					pChat.SendMsg(szBuffer, strlen(szBuffer), inet_addr(szDestHost), sDestPort);
				}
				else
				{
					iSendDataNo = 0;
					iReceiveDataNo_server = 0;
					Log::message("ok4\n");
				}
				break;
			case 5:
				if (iReceiveDataNo_server != 7)
				{
					sprintf_s(szBuffer, "s,7,2");
					pChat.SendMsg(szBuffer, strlen(szBuffer), inet_addr(szDestHost), sDestPort);
					iShoot_missile_num++;
				}
				else
				{
					iSendDataNo = 0;
					iReceiveDataNo_server = 0;
					iShoot_missile_num++;
					Log::message("ok5\n");
				}
				break;
			case 6:
				if (iReceiveDataNo_server != 8)
				{
					sprintf_s(szBuffer, "s,8");
					pChat.SendMsg(szBuffer, strlen(szBuffer), inet_addr(szDestHost), sDestPort);
				}
				else
				{
					iSendDataNo = 0;
					iReceiveDataNo_server = 0;
					Log::message("ok6\n");
				}
				break;
			}

		}

		if (user_type == 2)
		{
			switch (iSendDataNo)
			{
			case 4:
				if (iReceiveDataNo_client != 4)
				{
					sprintf_s(szBuffer, "c,4,1");
					pChat.SendMsg(szBuffer, strlen(szBuffer), inet_addr(szDestHost), sDestPort);
				}
				else
				{
					iSendDataNo = 0;
					iReceiveDataNo_client = 0;
					iShoot_missile_num++;
				}
				break;
			case 5:
				if (iReceiveDataNo_client != 5)
				{
					sprintf_s(szBuffer, "c,5,2");
					pChat.SendMsg(szBuffer, strlen(szBuffer), inet_addr(szDestHost), sDestPort);
					iShoot_missile_num++;
				}
				else
				{
					iSendDataNo = 0;
					iReceiveDataNo_client = 0;
				}
				break;
			}
			if (iReceiveDataNo_client == 8)
			{
				if (bIsGameSetted != 0)
				{
					bIsGameSetted = 0;
					iStartTrainNo = 0;

					if (_StartMenu.Start_Index == 0)
					{
						basicTraining.shutdown();
					}
					else
						lanjian07shoot.closeCursor();
					iShoot_missile_num = 2;
					extern_get_stat_index = 0;//这是检测是否在gui中的变量   再按ok后变为1

					_StartMenu.Restart();
					iSendDataNo = 0;
				}
			}
		}
	}

	return 1;
}

int AppWorldLogic::render()
{
	// The engine calls this function before rendering each render frame: correct behavior after the state of the node has been updated.
	return 1;
}

int AppWorldLogic::flush()
{
	// Write here code to be called before updating each physics frame: control physics in your application and put non-rendering calculations.
	// The engine calls flush() with the fixed rate (60 times per second by default) regardless of the FPS value.
	// WARNING: do not create, delete or change transformations of nodes here, because rendering is already in progress.
	return 1;
}
////////////////////////////////////////////////////////////////////////////////
// end of the main loop
////////////////////////////////////////////////////////////////////////////////

int AppWorldLogic::shutdown()
{
	// Write here code to be called on world shutdown: delete resources that were created during world script execution to avoid memory leaks.
	Log::message("Close World!\n");
	if (extern_SetWorldMod == 0)
		basicTraining.shutdown();
	else
	{
		lanjian07shoot.shutdown();
		// 🔧 修复: 退出时停止天气音效(雨、雪等)
		gui_setting.stopWeatherSounds();
	}
	BasicVbox.clear();
	
	if (m_pSerialPort)
	{
		m_pSerialPort->CloseListenTread();
		m_pSerialPort->ClosePort();
		delete m_pSerialPort;
	}
	return 1;
}

int AppWorldLogic::destroy()
{
	// Write here code to be called when the video mode is changed or the application is restarted (i.e. video_restart is called). It is used to reinitialize the graphics context.
	return 1;
}

int AppWorldLogic::save(const Unigine::StreamPtr &stream)
{
	// Write here code to be called when the world is saving its state (i.e. state_save is called): save custom user data to a file.
	UNIGINE_UNUSED(stream);
	return 1;
}

int AppWorldLogic::restore(const Unigine::StreamPtr &stream)
{
	// Write here code to be called when the world is restoring its state (i.e. state_restore is called): restore custom user data to a file here.
	UNIGINE_UNUSED(stream);
	return 1;
}

void AppWorldLogic::GetDeviceState()
{
	if (m_pFourthSerialPort)
	{
		if (zijian_state != m_pFourthSerialPort->zijian_state)
			zijian_state = m_pFourthSerialPort->zijian_state;
		if (gongzuo_state != m_pFourthSerialPort->gongzuo_state)
			gongzuo_state = m_pFourthSerialPort->gongzuo_state;
		if (hongwai_state != m_pFourthSerialPort->hongwai_state)
			hongwai_state = m_pFourthSerialPort->hongwai_state;

		zuo_state = m_pFourthSerialPort->zuo_state;
		you_state = m_pFourthSerialPort->you_state;
		queding_state = m_pFourthSerialPort->queding_state;
		shichang_state = m_pFourthSerialPort->shichang_state;
		//fashe_state = m_pFourthSerialPort->fashe_state;//发射状态的获取应该全部放在这个变量 
		// 🔧 修复后：添加调试日志
		static int last_fashe_state = -1;
		static int last_serial_fashe_state = -1; // 🔧 新增：记录上一次串口的fashe_state
		if (fashe_state != last_fashe_state)
		{
			Log::message("🔍 fashe_state状态变化: %d -> %d (位置: 第570行或第561行)\n", last_fashe_state, fashe_state);
			last_fashe_state = fashe_state;
		}

		// 🔧 修复：只在串口数据从0变为1（上升沿）时才设置fashe_state=1
		if (m_pFourthSerialPort->fashe_state==0)
		{
			fire_start_time=Game::get()->getTime();
			//fashe_state = 0; // 注释掉：不让串口的fashe_state==0时重置本地的fashe_state
			ex_bShootKeyState = 0;
			last_serial_fashe_state = 0;
		}
		else
		{
			ex_bShootKeyState = 1;

			// 🔧 只在检测到上升沿时设置fashe_state=1
			if (last_serial_fashe_state == 0)
			{
				fashe_state = 1; // 串口设备按下
				Log::message("🔑 检测到串口设备按下: 设置fashe_state=1\n");
			}
			ex_bShootKeyState =2;
			last_serial_fashe_state = 1;

			//if (Game::get()->getTime() - fire_start_time>0)
			//{
			//	fashe_state = 1;
			//	ex_bShootKeyState =2;
			//}			

		}
//		Log::message("zijian=%d,xuandan=%d,fashe=%d,yeshi=%d\n", zijian_state, xuandan_state, fashe_state, yeshi_state);
	}
}

void AppWorldLogic::GetAimLineAngle()
{
	switch (adjust_dir_no)
	{
	case 0://pitch,yaw
		yaw_speed = m_pSerialPort->pitch_speed;
		pitch_speed = m_pSerialPort->yaw_speed;
		break;
	case 1://-pitch,yaw
		yaw_speed = -m_pSerialPort->pitch_speed;
		pitch_speed = m_pSerialPort->yaw_speed;
		break;
	case 2://pitch,-yaw
		yaw_speed = m_pSerialPort->pitch_speed;
		pitch_speed = -m_pSerialPort->yaw_speed;
		break;
	case 3://-pitch,-yaw
		yaw_speed = -m_pSerialPort->pitch_speed;
		pitch_speed = -m_pSerialPort->yaw_speed;

	case 4://yaw,pitch
		yaw_speed = m_pSerialPort->yaw_speed;
		pitch_speed = m_pSerialPort->pitch_speed;
		break;
	case 5://-yaw,pitch
		yaw_speed = -m_pSerialPort->yaw_speed;
		pitch_speed = m_pSerialPort->pitch_speed;
		break;
	case 6://yaw,-pitch
		yaw_speed = m_pSerialPort->yaw_speed;
		pitch_speed = -m_pSerialPort->pitch_speed;
		break;
	case 7://-yaw,-pitch
		yaw_speed = -m_pSerialPort->yaw_speed;
		pitch_speed = -m_pSerialPort->pitch_speed;
		break;
	}
	//yaw_speed = 5 * yaw_speed;
	//pitch_speed = 5 * pitch_speed;
//	Log::message("yaw=%f,pitch=%f\n", yaw_speed, pitch_speed);
}

void AppWorldLogic::CreateWidgetCtrl()
{
	BasicVbox = WidgetVBox::create(basuic_gui);
	BasicVbox->setWidth(150);
	BasicVbox->setHeight(130);
	BasicVbox->setBackground(0);
	BasicVbox->setPosition(10, 10);



	if (extern_SetWorldMod == 0)
	{
		Basic_results_lab = WidgetLabel::create(basuic_gui);
		Basic_results_lab->setPosition(30, 120);
		Basic_results_lab->setFontSize(14);
		BasicVbox->addChild(Basic_results_lab->getWidget(), Gui::ALIGN_OVERLAP | Gui::ALIGN_BACKGROUND | Gui::ALIGN_EXPAND);
		basuic_gui->addChild(BasicVbox->getWidget(), Gui::ALIGN_OVERLAP);
	}
	else
	{
		Basic_results_lab = WidgetLabel::create(Gui::get());
		Basic_results_lab->setPosition(30, 110);
		Basic_results_lab->setFontSize(14);
		Basic_results_lab->setFontColor(vec4(0, 0, 0, 1));//黑色
		BasicVbox->addChild(Basic_results_lab->getWidget(), Gui::ALIGN_OVERLAP | Gui::ALIGN_EXPAND);

		Initial_aiming_position_lab = WidgetLabel::create(Gui::get());
		Initial_aiming_position_lab->setPosition(30, 130);
		Initial_aiming_position_lab->setFontSize(14);
		Initial_aiming_position_lab->setFontColor(vec4(0, 0, 0, 1));//黑色
		BasicVbox->addChild(Initial_aiming_position_lab->getWidget(), Gui::ALIGN_OVERLAP | Gui::ALIGN_EXPAND);


		deviation_correction_lab = WidgetLabel::create(Gui::get());
		deviation_correction_lab->setPosition(30, 150);
		deviation_correction_lab->setFontSize(14);
		deviation_correction_lab->setFontColor(vec4(0, 0, 0, 1));//黑色
		BasicVbox->addChild(deviation_correction_lab->getWidget(), Gui::ALIGN_OVERLAP | Gui::ALIGN_EXPAND);


		Tracking_smoothness_lab = WidgetLabel::create(Gui::get());
		Tracking_smoothness_lab->setPosition(30, 170);
		Tracking_smoothness_lab->setFontSize(14);
		Tracking_smoothness_lab->setFontColor(vec4(0, 0, 0, 1));//黑色
		BasicVbox->addChild(Tracking_smoothness_lab->getWidget(), Gui::ALIGN_OVERLAP | Gui::ALIGN_BACKGROUND | Gui::ALIGN_EXPAND);


		HitTarget_location_lab = WidgetLabel::create(Gui::get());
		HitTarget_location_lab->setPosition(30, 190);
		HitTarget_location_lab->setFontSize(14);
		HitTarget_location_lab->setFontColor(vec4(0, 0, 0, 1));//黑色
		BasicVbox->addChild(HitTarget_location_lab->getWidget(), Gui::ALIGN_OVERLAP | Gui::ALIGN_BACKGROUND | Gui::ALIGN_EXPAND);
		basuic_gui->addChild(BasicVbox->getWidget(), Gui::ALIGN_OVERLAP);
	}
	//missile_fly_time_label = WidgetLabel::create(Gui::get());
	//missile_fly_time_label->setFontSize(20);
	//missile_fly_time_label->setText(String::unicodeToUtf8(L"导弹飞行时间:--"));
	//missile_fly_time_label->setFontColor(vec4(1, 1, 1, 1));
	//missile_fly_time_label->setOrder(2);
	//Basic_results_lab->setPosition(30, 220);

	//BasicVbox->addChild(missile_fly_time_label->getWidget(), Gui::ALIGN_BACKGROUND | Gui::ALIGN_CENTER & Gui::ALIGN_TOP);//顶部中间位置

	//初始化控件后将其隐藏
	BasicVbox->setHidden(1);
}

void AppWorldLogic::ShowShootResult()
{
	if (extern_show_result_text == true)
	{
		if (bShootResultShowed == false)
		{
			if (extern_SetWorldMod == 0)
			{
				Basic_results_lab->setText(extern_shoot_result);
			}
			else
			{
				Basic_results_lab->setText(extern_shoot_result);
				Initial_aiming_position_lab->setText(extern_init_aim_pos);
				deviation_correction_lab->setText(extern_err_modi_time);
				Tracking_smoothness_lab->setText(extern_track_smooth);
				HitTarget_location_lab->setText(extern_hit_target_pos);
				//missile_fly_time_label->setText(String::unicodeToUtf8(L"导弹飞行时间:") + String::format("%.1f", ex_missile_fly_time) + String::unicodeToUtf8(L"秒"));
				//missile_fly_time_label->setText(String::unicodeToUtf8(L"导弹飞行时间:") + String::format("%.1f", 100.0) + String::unicodeToUtf8(L"秒"));

			}
			BasicVbox->setHidden(0);
			bShootResultShowed = true;
			retrun_ui_time = Game::get()->getTime();
		} 


	}
	else
	{
		if (bShootResultShowed)
		{
			BasicVbox->setHidden(1);
			bShootResultShowed = false;
		}
	}

}

char* AppWorldLogic::UnicodeToUtf8(const wchar_t* unicode)
{
	int len;
	len = WideCharToMultiByte(CP_UTF8, 0, unicode, -1, NULL, 0, NULL, NULL);
	char* szUtf8 = (char*)malloc(len + 1);
	memset(szUtf8, 0, len + 1);
	WideCharToMultiByte(CP_UTF8, 0, unicode, -1, szUtf8, len, NULL, NULL);
	return szUtf8;
}
int AppWorldLogic::GetComList_Reg()
{
	HKEY hkey;
	int result;
	int i = 0;
	int num;
	String strComName;//串口名称   
	String strDrName;//串口详细名称   
	result = RegOpenKeyEx(HKEY_LOCAL_MACHINE, _T("Hardware\\DeviceMap\\SerialComm"), NULL, KEY_READ, &hkey);
	if (ERROR_SUCCESS == result)   //   打开串口注册表      
	{
		TCHAR portName[0x100], commName[0x100];
		DWORD dwLong, dwSize;
		do
		{
			dwSize = sizeof(portName) / sizeof(TCHAR);
			dwLong = dwSize;
			result = RegEnumValue(hkey, i, portName, &dwLong, NULL, NULL, (LPBYTE)commName, &dwSize);
			if (ERROR_NO_MORE_ITEMS == result)
			{
				break;
			}
			strComName = commName;
			strDrName = portName;
			//Log::message("strComName=%s\n", strComName.get());
			num = strComName.substr(3, 2).getInt();
			Log::message("C0M=%d\n", num);
			i++;
		} while (1);
		RegCloseKey(hkey);
	}
	return num;
}

//基础训练UI控件初始化 

void AppWorldLogic::initBasicTrainUI()
{
	ui_vbox = WidgetVBox::create(Gui::get());
	ui_vbox->setOrder(6);
	//ui_vbox->setHidden(1);
	Gui::get()->addChild(ui_vbox->getWidget(), 1 << 6);

	usage_label = WidgetLabel::create(Gui::get());
	usage_label->setOrder(6);
	usage_label->setFontSize(20);
	usage_label->setPosition(0, 700);
	usage_label->setFontColor(vec4(0, 0, 1, 1));
	ui_vbox->addChild(usage_label->getWidget(), 1 << 6);
	//基础模式操作方式
	String usage_str = String::unicodeToUtf8(L"当前模式操作方式：\n地控转至“工作”状态，短按击发键开始训练\n");
	usage_str += String::unicodeToUtf8(L"Q:返回至菜单\n");
	usage_label->setText(usage_str);


}
//UI控件更新
void AppWorldLogic::updateBasicTrainUI(bool ishidden)
{
	//if (extern_SetWorldMod==0)
	//{
	//	ui_vbox->setHidden(0); 
	//}else 
	//{
	//	ui_vbox->setHidden(0);
	//}
	if (ui_vbox)
	{
		ui_vbox->setHidden(ishidden);

	}

}

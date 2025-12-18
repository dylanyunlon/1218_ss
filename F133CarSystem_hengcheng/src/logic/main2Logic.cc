#pragma once
#include "uart/ProtocolSender.h"
/*
*此文件由GUI工具生成
*文件功能：用于处理用户的逻辑相应代码
*功能说明：
*========================onButtonClick_XXXX
当页面中的按键按下后系统会调用对应的函数，XXX代表GUI工具里面的[ID值]名称，
如Button1,当返回值为false的时候系统将不再处理这个按键，返回true的时候系统将会继续处理此按键。比如SYS_BACK.
*========================onSlideWindowItemClick_XXXX(int index) 
当页面中存在滑动窗口并且用户点击了滑动窗口的图标后系统会调用此函数,XXX代表GUI工具里面的[ID值]名称，
如slideWindow1;index 代表按下图标的偏移值
*========================onSeekBarChange_XXXX(int progress) 
当页面中存在滑动条并且用户改变了进度后系统会调用此函数,XXX代表GUI工具里面的[ID值]名称，
如SeekBar1;progress 代表当前的进度值
*========================ogetListItemCount_XXXX() 
当页面中存在滑动列表的时候，更新的时候系统会调用此接口获取列表的总数目,XXX代表GUI工具里面的[ID值]名称，
如List1;返回值为当前列表的总条数
*========================oobtainListItemData_XXXX(ZKListView::ZKListItem *pListItem, int index)
 当页面中存在滑动列表的时候，更新的时候系统会调用此接口获取列表当前条目下的内容信息,XXX代表GUI工具里面的[ID值]名称，
如List1;pListItem 是贴图中的单条目对象，index是列表总目的偏移量。具体见函数说明
*========================常用接口===============
*LOGD(...)  打印调试信息的接口
*mTextXXXPtr->setText("****") 在控件TextXXX上显示文字****
*mButton1Ptr->setSelected(true); 将控件mButton1设置为选中模式，图片会切换成选中图片，按钮文字会切换为选中后的颜色
*mSeekBarPtr->setProgress(12) 在控件mSeekBar上将进度调整到12
*mListView1Ptr->refreshListView() 让mListView1 重新刷新，当列表数据变化后调用
*mDashbroadView1Ptr->setTargetAngle(120) 在控件mDashbroadView1上指针显示角度调整到120度
*
* 在Eclipse编辑器中  使用 "alt + /"  快捷键可以打开智能提示
*/

#include "net/context.h"
#include "link/context.h"
#include "uart/context.h"
#include "bt/context.h"
#include "media/audio_context.h"
#include "media/media_context.h"
#include "media/music_player.h"
#include "media/media_parser.h"
#include "system/setting.h"
#include "system/fm_emit.h"
#include "system/reverse.h"
#include "manager/LanguageManager.h"
#include "manager/ConfigManager.h"
#include "storage/StoragePreferences.h"
#include "misc/storage.h"
#include "fy/files.hpp"
#include "net/NetManager.h"
#include "os/MountMonitor.h"
#include "system/usb_monitor.h"
#include "tire/tire_parse.h"
#include "sysapp_context.h"
#include "utils/BitmapHelper.h"
#include <base/ui_handler.h>
#include "system/hardware.h"
#include "utils/TimeHelper.h"
#include "mode_observer.h"

#define WIFIMANAGER			NETMANAGER->getWifiManager()

#define QUERY_LINK_AUTH_TIMER	3
#define SWITCH_ADB_TIMER	4
#define MUSIC_ERROR_TIMER	20

#define SCREEN_WIDTH	1024  // 根据实际屏幕宽度调整

static bool _s_need_reopen_linkview;
static bool _is_in_reverse_mode = false;
static bool _is_exiting_reverse = false;

/**
 * 注册定时器
 * 填充数组用于注册定时器
 * 注意：id不能重复
 */
static S_ACTIVITY_TIMEER REGISTER_ACTIVITY_TIMER_TAB[] = {
	//{0,  6000}, //定时器id=0, 时间间隔6秒
	//{1,  1000},
};

bool handle_main_page_back() {
    LOGD("Back button pressed");
    return false; // 让系统处理，会调用 EASYUICONTEXT->goBack()
}

static void entry_lylink_ftu() {
	if (!sys::reverse_does_enter_status()) {
		EASYUICONTEXT->openActivity("lylinkviewActivity");
		_s_need_reopen_linkview = false;
	} else {
		LOGD("Is reverse status !!!\n");
		lk::video_stop();
		_s_need_reopen_linkview = true;
	}
}

static void parser() {

}

static void update_main_music_time() {

}

static void _update_music_info() {

}

static void _update_music_progress() {

}

/**
 * 切换Window6和Window7窗口
 */
static void _switch_app_window() {
	if (mWindow6Ptr->isWndShow()) {
		mWindow6Ptr->hideWnd();
		mWindow7Ptr->showWnd();
		mStatusRadioGroupPtr->setCheckedID(ID_MAIN2_RadioButton1);
	} else {
		mWindow7Ptr->hideWnd();
		mWindow6Ptr->showWnd();
		mStatusRadioGroupPtr->setCheckedID(ID_MAIN2_RadioButton0);
	}
}

//namespace{
//class AppSlidePageChangeListener : public ZKSlideWindow::ISlidePageChangeListener {
//protected:
//	virtual void onSlidePageChange(ZKSlideWindow *pSlideWindow, int page) {
//		mStatusRadioGroupPtr->setCheckedID((page == 0) ? ID_MAIN2_RadioButton0 : ID_MAIN2_RadioButton1);
//	}
//};
//}
//static AppSlidePageChangeListener _s_app_slide_page_change_listener;


static void set_back_pic() {
	bitmap_t *bg_bmp = NULL;
	BitmapHelper::loadBitmapFromFile(bg_bmp, CONFIGMANAGER->getResFilePath("HomePage/car_home_wallpaper_first.jpg").c_str(), 3);
	mmain2_BgPtr->setBackgroundBmp(bg_bmp);

	mandroidautoPage2ButtonPtr->setBackgroundPic(CONFIGMANAGER->getResFilePath("/HomePage/icon_android_auto_n.png").c_str());
	mmiracastPage2ButtonPtr->setBackgroundPic(CONFIGMANAGER->getResFilePath("/HomePage/icon_miracast_n.png").c_str());
	mcarplayPage2ButtonPtr->setBackgroundPic(CONFIGMANAGER->getResFilePath("/HomePage/icon_apple_carplay_n.png").c_str());
	mmusicPage2ButtonPtr->setBackgroundPic(CONFIGMANAGER->getResFilePath("/HomePage/icon_music_n.png").c_str());
	msettingPage2ButtonPtr->setBackgroundPic(CONFIGMANAGER->getResFilePath("/HomePage/icon_setttings_n.png").c_str());
	mvideoPage2ButtonPtr->setBackgroundPic(CONFIGMANAGER->getResFilePath("/HomePage/icon_video_n.png").c_str());
	mairplayPage2ButtonPtr->setBackgroundPic(CONFIGMANAGER->getResFilePath("/HomePage/icon_airplay_n.png").c_str());
	maudiooutputButtonPtr->setBackgroundPic(CONFIGMANAGER->getResFilePath("/HomePage/icon_fm_n.png").c_str());
	malbumPage2ButtonPtr->setBackgroundPic(CONFIGMANAGER->getResFilePath("/HomePage/icon_gallery_n.png").c_str());
	mbluetoothPage2ButtonPtr->setBackgroundPic(CONFIGMANAGER->getResFilePath("/HomePage/icon_bluetooth_n.png").c_str());
	maicastPage2ButtonPtr->setBackgroundPic(CONFIGMANAGER->getResFilePath("/HomePage/icon_aicast_n.png").c_str());
}

/**
 * 当界面构造时触发
 */
static void onUI_init(){
	_is_in_reverse_mode = false;
	_is_exiting_reverse = false;
	// 初始显示Window6，隐藏Window7
	mWindow6Ptr->showWnd();
	mWindow7Ptr->hideWnd();
	mStatusRadioGroupPtr->setCheckedID(ID_MAIN2_RadioButton0);
}

/**
 * 当切换到该界面时触发
 */
static void onUI_intent(const Intent *intentPtr) {
    if (intentPtr != NULL) {
        //TODO
    }
	mWindow6Ptr->showWnd();
	mWindow7Ptr->hideWnd();
	mStatusRadioGroupPtr->setCheckedID(ID_MAIN2_RadioButton0);
}

/*
 * 当界面显示时触发
 */
static void onUI_show() {
    set_back_pic();
	mode::set_switch_mode(E_SWITCH_MODE_NULL);
	LOGD("[main2] Activity shown");
	_is_in_reverse_mode = false;
	// 确保显示Window6
//	mWindow6Ptr->showWnd();
//	mWindow7Ptr->hideWnd();
//	mStatusRadioGroupPtr->setCheckedID(ID_MAIN2_RadioButton0);
}

/*
 * 当界面隐藏时触发
 */
static void onUI_hide() {
	mmain2_BgPtr->setBackgroundBmp(NULL);
	mandroidautoPage2ButtonPtr->setBackgroundPic(NULL);
	mmiracastPage2ButtonPtr->setBackgroundPic(NULL);
	mcarplayPage2ButtonPtr->setBackgroundPic(NULL);
	mmusicPage2ButtonPtr->setBackgroundPic(NULL);
	msettingPage2ButtonPtr->setBackgroundPic(NULL);
	mvideoPage2ButtonPtr->setBackgroundPic(NULL);
	mairplayPage2ButtonPtr->setBackgroundPic(NULL);
	maudiooutputButtonPtr->setBackgroundPic(NULL);
	malbumPage2ButtonPtr->setBackgroundPic(NULL);
	mbluetoothPage2ButtonPtr->setBackgroundPic(NULL);
	maicastPage2ButtonPtr->setBackgroundPic(NULL);
}

/*
 * 当界面完全退出时触发
 */
static void onUI_quit() {
	mmain2_BgPtr->setBackgroundBmp(NULL);
	mandroidautoPage2ButtonPtr->setBackgroundPic(NULL);
	mmiracastPage2ButtonPtr->setBackgroundPic(NULL);
	mcarplayPage2ButtonPtr->setBackgroundPic(NULL);
	mmusicPage2ButtonPtr->setBackgroundPic(NULL);
	msettingPage2ButtonPtr->setBackgroundPic(NULL);
	mvideoPage2ButtonPtr->setBackgroundPic(NULL);
	mairplayPage2ButtonPtr->setBackgroundPic(NULL);
	maudiooutputButtonPtr->setBackgroundPic(NULL);
	malbumPage2ButtonPtr->setBackgroundPic(NULL);
	mbluetoothPage2ButtonPtr->setBackgroundPic(NULL);
	maicastPage2ButtonPtr->setBackgroundPic(NULL);
}

/**
 * 返回键处理 - 切换窗口
 */
static bool onUI_back() {
	_switch_app_window();
	return false;
}

/**
 * 串口数据回调接口
 */
static void onProtocolDataUpdate(const SProtocolData &data) {

}

/**
 * 定时器触发函数
 * 不建议在此函数中写耗时操作，否则将影响UI刷新
 * 参数： id
 *         当前所触发定时器的id，与注册时的id相同
 * 返回值: true
 *             继续运行当前定时器
 *         false
 *             停止运行当前定时器
 */
static bool onUI_Timer(int id){
	switch (id) {
	case 0: {
		unsigned long freeram = 0;
	}
		break;
	case 1: {

	}
		break;
	case QUERY_LINK_AUTH_TIMER:		// 查询互联授权状态
		lk::query_is_authorized();
		return false;
	case SWITCH_ADB_TIMER: {
		if (strcmp("UpgradeActivity", EASYUICONTEXT->currentAppName()) == 0) {
			app::hide_topbar();
		}
		if (sys::setting::is_usb_adb_enabled()) {
			if (sys::get_usb_mode() != E_USB_MODE_DEVICE) {
				sys::change_usb_mode(E_USB_MODE_DEVICE);
			}
		} else {
			sys::set_usb_config(E_USB_MODE_HOST);
		}

		// unmute
		uart::set_amplifier_mute(1);
	}
		return false;
	case MUSIC_ERROR_TIMER:
		media::music_next(true);
		return false;
    case base::TIMER_UI_HANDLER:
      return base::UiHandler::onTimer();
      break;
	default:
		break;
	}
    return true;
}

/**
 * 有新的触摸事件时触发
 * 参数：ev
 *         新的触摸事件
 * 返回值：true
 *            表示该触摸事件在此被拦截，系统不再将此触摸事件传递到控件上
 *         false
 *            触摸事件将继续传递到控件上
 */

static void open_linkhelp_activity(link_mode_e mode) {
	Intent *i = new Intent;
	i->putExtra("link_mode", fy::format("%d", mode));
	LOGD("[main2] choose link mode %s\n", sys::setting::get_link_mode_str(mode));
	EASYUICONTEXT->openActivity("linkhelpActivity", i);
}

static void _change_link_app(link_mode_e mode) {
	switch (mode) {
	case E_LINK_MODE_HICAR:
	case E_LINK_MODE_ANDROIDAUTO:
	case E_LINK_MODE_CARPLAY:
		if (net::get_mode() != E_NET_MODE_AP) { net::change_mode(E_NET_MODE_AP);}
		break;
	case E_LINK_MODE_AIRPLAY:
		if (net::get_mode() != E_NET_MODE_AP) { net::change_mode(E_NET_MODE_AP); }
		break;
	case E_LINK_MODE_CARLIFE:
		if (net::get_mode() != E_NET_MODE_WIFI) { net::change_mode(E_NET_MODE_WIFI); }
		break;
	case E_LINK_MODE_MIRACAST:
	case E_LINK_MODE_LYLINK:
		if (net::get_mode() != E_NET_MODE_P2P) { net::change_mode(E_NET_MODE_P2P); }
		break;
	default:
		break;
	}
	open_linkhelp_activity(mode);
}

static void open_link_activity(link_mode_e mode) {
	LYLINK_TYPE_E link_type = lk::get_lylink_type();
	switch(mode) {
	case E_LINK_MODE_CARPLAY:
		if ((link_type == LINK_TYPE_WIFICP) || (link_type == LINK_TYPE_USBCP)) {
			EASYUICONTEXT->openActivity("lylinkviewActivity");
			return;
		}
		break;
	case E_LINK_MODE_ANDROIDAUTO:
		if ((link_type == LINK_TYPE_WIFIAUTO) || (link_type == LINK_TYPE_USBAUTO)) {
			EASYUICONTEXT->openActivity("lylinkviewActivity");
			return;
		}
		break;
	case E_LINK_MODE_CARLIFE:
		if ((link_type == LINK_TYPE_WIFILIFE) || (link_type == LINK_TYPE_USBLIFE)) {
			EASYUICONTEXT->openActivity("lylinkviewActivity");
			return;
		}
		break;
	case E_LINK_MODE_HICAR:
		if ((link_type == LINK_TYPE_WIFIHICAR) || (link_type == LINK_TYPE_USBHICAR)) {
			EASYUICONTEXT->openActivity("lylinkviewActivity");
			return;
		}
		break;
	case E_LINK_MODE_MIRACAST:
		if (link_type == LINK_TYPE_MIRACAST) {
			EASYUICONTEXT->openActivity("lylinkviewActivity");
			return;
		}
		break;
	case E_LINK_MODE_LYLINK:
		if (link_type == LINK_TYPE_WIFILY) {
			EASYUICONTEXT->openActivity("lylinkviewActivity");
			return;
		}
		break;
	case E_LINK_MODE_AIRPLAY:
		if (link_type == LINK_TYPE_AIRPLAY) {
			EASYUICONTEXT->openActivity("lylinkviewActivity");
			return;
		}
		break;
	default:
		break;
	}
	if (lk::is_connected()) {
		mlinkTipsWindowPtr->showWnd();
		return;
	}

	if (mode == E_LINK_MODE_AIRPLAY || mode == E_LINK_MODE_LYLINK || mode ==E_LINK_MODE_MIRACAST) {
		if (bt::is_on()) {
			bt::power_off();
		}
	} else {
		if (!bt::is_on()) {
			bt::power_on();
		}
	}

	open_linkhelp_activity(mode);
}

static bool onmain2ActivityTouchEvent(const MotionEvent &ev) {
	static MotionEvent down_ev;
	static bool allow_switch;

	LayoutPosition pos = EASYUICONTEXT->getNaviBar()->getPosition();
	if (pos.mTop != -pos.mHeight) {	return false; } 	// 导航栏下滑了

	switch (ev.mActionStatus) {
	case MotionEvent::E_ACTION_DOWN:	//触摸按下
		allow_switch = true;
		down_ev = ev;
		break;
	case MotionEvent::E_ACTION_MOVE:	//触摸滑动
		break;
//	case MotionEvent::E_ACTION_UP:  	//触摸抬起
//		// 检测水平滑动距离，超过屏幕宽度的1/10则切换窗口
//		if (allow_switch && (abs(ev.mX - down_ev.mX) >= SCREEN_WIDTH / 10)) {
//			_switch_app_window();
//		}
//		allow_switch = false;
//		break;
	case MotionEvent::E_ACTION_UP:  //触摸抬起
	    // 检测水平滑动距离,超过屏幕宽度的1/10则切换窗口
	    if (allow_switch && (abs(ev.mX - down_ev.mX) >= SCREEN_WIDTH / 10)) {
	        int delta_x = ev.mX - down_ev.mX;
	        LOGD("[main2] delta_x = %d", delta_x);

	        int current_id = mStatusRadioGroupPtr->getCheckedID();
	        LOGD("[main2] current_id = %d", current_id);

	        // window6 (RadioButton6): 只能往左滑动 (delta_x < 0)
	        // window7 (RadioButton7): 只能往右滑动 (delta_x > 0)
	        bool allow_change = true;
	        LOGD("[main2] allow_change 初始值 = %d", allow_change);

	        if (current_id == 22001 && delta_x > 0) {
	            allow_change = false;
	        } else if (current_id == 22002 && delta_x < 0) {
	            allow_change = false;
	        }

	        if (allow_change) {
	            _switch_app_window();
	        } else {
	        }
	    } else {
	        LOGD("[main2] 未进入滑动切换判断: allow_switch=%d, 滑动距离=%d, 阈值=%d",
	             allow_switch, abs(ev.mX - down_ev.mX), SCREEN_WIDTH / 10);
	    }

	    allow_switch = false;
	    break;
	default:
		break;
	}
	return false;
}

static void onCheckedChanged_StatusRadioGroup(ZKRadioGroup* pRadioGroup, int checkedID) {
    LOGD(" RadioGroup StatusRadioGroup checked %d", checkedID);
    // 根据RadioButton选择切换窗口
    if (checkedID == ID_MAIN2_RadioButton0) {
        if (!mWindow6Ptr->isWndShow()) {
            mWindow7Ptr->hideWnd();
            mWindow6Ptr->showWnd();
        }
    } else if (checkedID == ID_MAIN2_RadioButton1) {
        if (!mWindow7Ptr->isWndShow()) {
            mWindow6Ptr->hideWnd();
            mWindow7Ptr->showWnd();
        }
    }
}

static bool onButtonClick_carplayPage2Button(ZKButton *pButton) {
    LOGD(" ButtonClick carplayButton !!!\n");
    open_link_activity(E_LINK_MODE_CARPLAY);
    return false;
}

static bool onButtonClick_androidautoPage2Button(ZKButton *pButton) {
    LOGD(" ButtonClick androidautoButton !!!\n");
    open_link_activity(E_LINK_MODE_ANDROIDAUTO);
    return false;
}

static bool onButtonClick_airplayPage2Button(ZKButton *pButton) {
    LOGD(" ButtonClick airpalyButton !!!\n");
    open_link_activity(E_LINK_MODE_AIRPLAY);
    return false;
}

static bool onButtonClick_aicastPage2Button(ZKButton *pButton) {
    open_link_activity(E_LINK_MODE_LYLINK);
    return false;
}

static bool onButtonClick_miracastPage2Button(ZKButton *pButton) {
    LOGD(" ButtonClick miracastPage2Button !!!\n");
    open_link_activity(E_LINK_MODE_MIRACAST);
    return false;
}

static bool onButtonClick_bluetoothPage2Button(ZKButton *pButton) {
    LOGD(" ButtonClick bluetoothPage2Button !!!\n");
    if (lk::is_connected()) {
		mlinkTipsWindowPtr->showWnd();
		return false;
	}
	EASYUICONTEXT->openActivity("btsettingActivity");
    return false;
}

static bool onButtonClick_musicPage2Button(ZKButton *pButton) {
    LOGD(" ButtonClick musicPage2Button !!!\n");
    if (lk::is_connected()) {
		mlinkTipsWindowPtr->showWnd();
		return false;
	}
	EASYUICONTEXT->openActivity("musicActivity");
    return false;
}

static bool onButtonClick_videoPage2Button(ZKButton *pButton) {
    LOGD(" ButtonClick videoPage2Button !!!\n");
    if (lk::is_connected()) {
		mlinkTipsWindowPtr->showWnd();
		return false;
	}
	EASYUICONTEXT->openActivity("videoActivity");
    return false;
}

static bool onButtonClick_albumPage2Button(ZKButton *pButton) {
    LOGD(" ButtonClick albumPage2Button !!!\n");
    if (lk::is_connected()) {
		mlinkTipsWindowPtr->showWnd();
		return false;
	}
	EASYUICONTEXT->openActivity("PhotoAlbumActivity");
    return false;
}

static bool onButtonClick_settingPage2Button(ZKButton *pButton) {
    LOGD(" ButtonClick settingButton !!!\n");
    EASYUICONTEXT->openActivity("setshowActivity");
    return false;
}

static bool onButtonClick_audiooutputButton(ZKButton *pButton) {
    LOGD(" ButtonClick audiooutputButton !!!\n");
    EASYUICONTEXT->openActivity("FMemitActivity");
    return false;
}

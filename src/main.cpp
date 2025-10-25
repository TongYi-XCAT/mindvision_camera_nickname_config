#include <CameraApi.h>

#include <opencv4/opencv2/opencv.hpp>

#include <iostream>
#include <thread>

#include "../inc/termial_color.hpp"

// 用于状态检查的宏
#define CHECK if(process_state != 0) throw std::runtime_error(analyse_state(process_state));

using std::cout;
using std::endl;

/**
 * @brief 把状态码翻译成文本
 * @param state 状态码
 */
std::string analyse_state(int state);

int main(int argc, char * argv[])
{
    int process_state = -1;     // 指示程序的状态
    int camera_amount = 1;      // 程序识别到的相机的个数
    tSdkCameraDevInfo camera_list[1];       // 相机列表，类型来自SDK定义
    int camera_handle;          // 相机句柄
    int parameter_team;         // 参数组名
    int ae_target;              // 自动曝光目标值
    tSdkCameraCapbility camera_capbility;   // 整合的设备描述信息

    // 开始MV相机配置
    // 套上CHECK后处理
    try{
        // 使能SDK，之后才能够调用SDK接口
        process_state = CameraSdkInit(0);CHECK

        // 查看设备信息
        // 枚举连上电脑的相机设备
        process_state = CameraEnumerateDevice(camera_list, &camera_amount);CHECK
        cout << "产品系列：" << camera_list[0].acProductSeries << endl;
        cout << "产品名称：" << camera_list[0].acProductName << endl;
        cout << "产品唯一序列号：" << camera_list[0].acSn << endl;
        cout << "该型号相机在该电脑上的实例索引号，用于区分同型号多相机：" << camera_list[0].uInstance << endl;
        cout << "初始化接口使用的设备昵称：" << camera_list[0].acFriendlyName << endl;
        // 相机初始化
        CameraInit(&camera_list[0], emSdkParameterMode::PARAM_MODE_BY_NAME, emSdkParameterTeam::PARAMETER_TEAM_B, &camera_handle);

        cout << "-----------------------" << endl;

        // 接下来是设备描述信息
        process_state = CameraGetCapability(camera_handle, &camera_capbility);CHECK
        cout << "相机输出图像格式的种类个数，即 pMediaTypeDesc 数组的大小：" << camera_capbility.iMediaTypdeDesc << endl;
        cout << "相机输出的图像数据格式：" << camera_capbility.pMediaTypeDesc->acDescription << endl;
        cout << "指示该相机中用于保存用户数据区的最大长度。为 0 表示无：" << camera_capbility.iUserDataMaxLen << endl;
        cout << "指示该设备是否支持从设备中读写参数组。 1 为支持， 0 不支持：" << camera_capbility.bParamInDevice << endl;
        cout << "是否是黑白相机：" << camera_capbility.sIspCapacity.bMonoSensor << endl;
        cout << "相机支持的速度模式的个数：" << camera_capbility.iFrameSpeedDesc << endl;
        int temp_frame_speed = 0;
        process_state = CameraGetFrameSpeed(camera_handle, &temp_frame_speed); CHECK
        cout << "当前相机所处的速度模式：" << temp_frame_speed << endl;

        // 接下来是现在的参数配置
        tSdkImageResolution image_resolution;
        process_state = CameraGetImageResolution(camera_handle, &image_resolution);CHECK
        cout << "输出图像宽度：" << image_resolution.iWidth << endl;
        cout << "输出图像高度：" << image_resolution.iHeight << endl;
        int ae_state;
        process_state = CameraGetAeState(camera_handle, &ae_state);
        cout << "自动曝光是否使能：" << ae_state << endl;
        int ae_target;
        process_state = CameraGetAeTarget(camera_handle, &ae_target);
        cout << "自动曝光目标亮度值：" << ae_target << endl;
        std::string n = "                                ";
        CameraGetFriendlyName(camera_handle, n.data());
        cout << "得到的昵称是：" << n << endl;

        CameraUnInit(camera_handle);
        }
    catch(std::runtime_error err){
        std::cout << RED << err.what() << std::endl;
    }

    return 0;
}

std::string analyse_state(int state)
{
    switch (state) {
    case CAMERA_STATUS_SUCCESS:                 return "操作成功";
    case CAMERA_STATUS_FAILED:                  return "操作失败";
    case CAMERA_STATUS_INTERNAL_ERROR:          return "内部错误";
    case CAMERA_STATUS_UNKNOW:                  return "未知错误";
    case CAMERA_STATUS_NOT_SUPPORTED:           return "不支持该功能";
    case CAMERA_STATUS_NOT_INITIALIZED:         return "初始化未完成";
    case CAMERA_STATUS_PARAMETER_INVALID:       return "参数无效";
    case CAMERA_STATUS_PARAMETER_OUT_OF_BOUND:  return "参数越界";
    case CAMERA_STATUS_UNENABLED:               return "未使能";
    case CAMERA_STATUS_USER_CANCEL:             return "用户手动取消了，比如roi面板点击取消，返回";
    case CAMERA_STATUS_PATH_NOT_FOUND:          return "注册表中没有找到对应的路径";
    case CAMERA_STATUS_SIZE_DISMATCH:           return "获得图像数据长度和定义的尺寸不匹配";
    case CAMERA_STATUS_TIME_OUT:                return "超时错误";
    case CAMERA_STATUS_IO_ERROR:                return "硬件IO错误";
    case CAMERA_STATUS_COMM_ERROR:              return "通讯错误";
    case CAMERA_STATUS_BUS_ERROR:               return "总线错误";
    case CAMERA_STATUS_NO_DEVICE_FOUND:         return "没有发现设备";
    case CAMERA_STATUS_NO_LOGIC_DEVICE_FOUND:   return "未找到逻辑设备";
    case CAMERA_STATUS_DEVICE_IS_OPENED:        return "设备已经打开";
    case CAMERA_STATUS_DEVICE_IS_CLOSED:        return "设备已经关闭";
    case CAMERA_STATUS_DEVICE_VEDIO_CLOSED:     return "没有打开设备视频，调用录像相关的函数时，如果相机视频没有打开，则回返回该错误。";
    case CAMERA_STATUS_NO_MEMORY:               return "没有足够系统内存";
    case CAMERA_STATUS_FILE_CREATE_FAILED:      return "创建文件失败";
    case CAMERA_STATUS_FILE_INVALID:            return "文件格式无效";
    case CAMERA_STATUS_WRITE_PROTECTED:         return "写保护，不可写";
    case CAMERA_STATUS_GRAB_FAILED:             return "数据采集失败";
    case CAMERA_STATUS_LOST_DATA:               return "数据丢失，不完整";
    case CAMERA_STATUS_EOF_ERROR:               return "未接收到帧结束符";
    case CAMERA_STATUS_BUSY:                    return "正忙(上一次操作还在进行中)，此次操作不能进行";
    case CAMERA_STATUS_WAIT:                    return "需要等待(进行操作的条件不成立)，可以再次尝试trf";
    case CAMERA_STATUS_IN_PROCESS:              return "正在进行，已经被操作过";
    default:                                    return "不在常见错误码里，错误码："+std::to_string(state);
    }
}
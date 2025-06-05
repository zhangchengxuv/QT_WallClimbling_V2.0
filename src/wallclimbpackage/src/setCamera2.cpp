// Camera2DataThread
#include "mainwindow.h"


void Camera2DataThread::run()
{
    // int qos = 10;
    rclcpp::QoS video_qos(2);
    video_qos.keep_last(2);
    video_qos.best_effort();
    video_qos.durability_volatile();
    camera2_node_cpp = rclcpp::Node::make_shared("camera_2_node");
    camera2_sub_ = camera2_node_cpp->create_subscription<sensor_msgs::msg::CompressedImage>(
        "camera_2",1, std::bind(&Camera2DataThread::camera2_back, this, std::placeholders::_1));
    rclcpp::spin(camera2_node_cpp);
}

void Camera2DataThread::camera2_back(const sensor_msgs::msg::CompressedImage::SharedPtr img_msg_2)
{
    // 将ROS压缩图像消息转换为OpenCV图像
    cv_bridge::CvImagePtr cv_ptr_2 = cv_bridge::toCvCopy(img_msg_2, sensor_msgs::image_encodings::BGR8);
    // qDebug() << "";
    // QThread::sleep(0.01);
    img2 = cv_ptr_2->image;
    emit image_2Emit(img2);

}

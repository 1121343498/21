## 说明
淘宝能买到的不到50元的esp32触摸屏模块，非常有性价比，然而开源的资料不多，能让小白开箱即用的更少。这个项目通过platformIO写了一个双轴步进电机控制器

![输入图片说明](assets/image.png)
![alt text](assets/image2.jpg)

## 功能
0. 双轴步进电机控制
1. 触摸屏控制
2. 可以记住步进电机内参，如步距角和细分，可自动换算转速
3. WIFI功能，支持联网控制，支持web网页控制
4. 脱机运行宏命令。本机可存储多段宏命令，编写后可反复自动运行
5. 优雅的串口调试功能
![alt text](assets/image3.png)

## 配置指南：

0. 配置好platformIO环境，用VSCODE打开这个项目文件夹
1. 等待platformIO初始化 (一直初始化失败就[配置一下host](https://github-hosts.tinsfox.com/)),记事本用管理员打开，然后编辑。



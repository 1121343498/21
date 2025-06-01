## 说明
淘宝能买到的不到50元的esp32触摸屏模块，非常有性价比，然而开源的资料不多，能让小白开箱即用的更少。这个项目通过platformIO写了一个开箱即用的lvgl模板，可能是最好用的方案了

![输入图片说明](assets/image.png)


## 要做的事情：

0. 配置好platformIO环境，用VSCODE打开这个项目文件夹
1. 等待platformIO初始化 (一直初始化失败就[配置一下host](https://github-hosts.tinsfox.com/)),记事本用管理员打开，然后编辑。
2. 将`/assets/User_Setup.h`中的东西替换到 `.pio\libdeps\esp32dev\TFT_eSPI\User_Setup.h`
3. 将`/assets/lv_conf.h`中放到 `.pio\libdeps\esp32dev\lv_conf.h`

编译上传即可


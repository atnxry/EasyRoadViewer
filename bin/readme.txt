SQLite3数据库操作
  打开数据库  : sqlite3.exe ./ad.db
  查询所有记录: select * from ad_tbl;
  删除所有记录: delete from ad_tbl;
  执行sql文件 : .read ad.sql

版本压缩
  1.双击setup.bat自动生成压缩包LedoViewer.zip
  2.如果压缩包制作失败,请检查是否安装7z,并打开setup.bat脚本修改7z的本地安装绝对路径
  
版本部署
  1.删除或备份旧的版本
  2.解压新版本压缩包
  3.开始-运行-cmd进入命令行,执行如下命令创建行政区划配置数据库文件
    cd /d LedoViewer生成部署目录绝对路径(如C:\Program Files\LediViewer\bin\)
	C:\Program Files\LediViewer\bin\bin>sqlite3.exe ad.db
	SQLite version 3.41.2 2023-03-22 11:56:21
	Enter ".help" for usage hints.
	sqlite> .read ad.sql
	sqlite> select * from ad_tbl;
	  北京市|Beijng shi|110000|BJ|1|北京市|北京市||北京市
	  东城区|Dongcheng Qu|110101|DCQ|8|北京市|北京市||东城区
	  西城区|Xicheng Qu|110102|XCQ|8|北京市|北京市||西城区
	  崇文区|Chongwen Qu|110103|CWQ|8|北京市|北京市||崇文区
	  宣武区|Xuanwu Qu|110104|XWQ|8|北京市|北京市||宣武区
	  朝阳区|Chaoyang Qu|110105|CYQ|8|北京市|北京市||朝阳区
	  四川省|Sichuan Sheng|510000|SC|1|四川省|四川省||四川省
	  锦江区|Jinjiang Qu|510104|JJQ|8|四川省|成都市||锦江区
	  青羊区|Qingyang Qu|510105|QYQ|8|四川省|成都市||青羊区
	  金牛区|Jinniu Qu|510106|JNQ|8|四川省|成都市||金牛区
	  武侯区|Wuhou Qu|510107|WHQ|8|四川省|成都市||武侯区
	  金堂县|Jintang Xian|510121|JNT|4|四川省|成都市||金堂县
	  双流县|Shuangliu Xian|510122|SLU|4|四川省|成都市||双流县
	  辽宁省|Liaoning Sheng|210000|LN|1|辽宁省|辽宁省||辽宁省
	sqlite> ^Z
   3.删除已有的xml配置文件
   4.双击LedoViewer.exe打开软件
	



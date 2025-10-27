#include "client.h"
#include <stdint.h>
char myname[20];    //用于保存本地名字
char signname[40];  //用于保存个性签名
char mylocalname[20]; //用于保存传输文件来源的名字
char fsignname[40]; //用于保存文件传输名字
//********************************网络连接***************************

void expression(char name[],char msg[])
{
	if(strcmp(msg,"/xl") == 0)
	{
	    sprintf(msg,"表情：%s 做了个笑脸 ☺:-D",name);
	}
	if(strcmp(msg,"/js") == 0)
	{
	    sprintf(msg,"表情：%s 很沮丧 ☹ :-(",name);
	}
	if(strcmp(msg,"/jy") == 0)
	{
	    sprintf(msg,"表情：%s 很惊讶 :-O",name);
	}
	if(strcmp(msg,"/hh") == 0)
	{
	    sprintf(msg,"表情：哈哈 ^_^");
	}
	if(strcmp(msg,"/kkl") == 0)
	{
	    sprintf(msg,"表情：%s 快哭了 T_T",name);
	}
	if(strcmp(msg,"/zk") == 0)
	{
	    sprintf(msg,"表情：%s 抓狂 >_<",name);
	}
	if(strcmp(msg,"/mmj") == 0)
	{
	    sprintf(msg,"表情：喵喵叫 (=^_^=)");
	}
	if(strcmp(msg,"/yd") == 0)
	{
	    sprintf(msg,"表情：晕 (×_×)");
	}
	if(strcmp(msg,"/zt") == 0)
	{
	    sprintf(msg,"表情：猪头 ^(oo)^");
	}
	if(strcmp(msg,"/dgx") == 0)
	{
	    sprintf(msg,"表情：大狗熊  (￣(工)￣)");
	}
	if(strcmp(msg,"/bz") == 0)
	{
	    sprintf(msg,"表情：闭嘴吧你 :-x");
	}
}


void handle_password(char *pass) //用*代替密码
{
	int i=0;
	system("stty -icanon"); //设置一次性读完操作，即getchar()不用回车也能获取字符
	system("stty -echo");   //关闭回显，即输入任何字符都不显示
	while(i < 16)
	{
		pass[i]=getchar();                    //获取键盘的值到数组中
		if(i == 0 && pass[i] == BACKSPACE)
		{
			i=0;           //若开始没有值，输入删除，则，不算值
			pass[i]='\0';
			continue;
		}
		else if(pass[i] == BACKSPACE)
		{
			printf("\b \b");//若删除，则光标前移，输空格覆盖，再光标前移
			pass[i]='\0';
			i=i-1;                    //返回到前一个值继续输入
			continue;                 //结束当前循环
		}
		else if(pass[i] == '\n')          //若按回车则，输入结束
		{
			pass[i]='\0';
			break;
		}
		else
		{
			printf("*");
		}
		i++;
	}
	system("stty echo");               //开启回显
	system("stty icanon");           //关闭一次性读完操作，即getchar()必须回车也能获取字符
	
}


//连接服务器
int Connect_Server(void)
{
	//创建套接字
	int client_socket = socket(AF_INET, SOCK_STREAM, 0);
	if(client_socket == -1)
	{
		perror("socket error");
		return -1;
	}
	//链接服务器
	struct sockaddr_in addr;
	memset(&addr, 0, sizeof(addr));
	addr.sin_family = AF_INET;
	addr.sin_port = htons(PORT);
	inet_aton("127.0.0.1",&(addr.sin_addr));
    //  inet_aton("192.168.47.128",&(addr.sin_addr));
	
	int ret = connect(client_socket,(struct sockaddr *)&addr, sizeof(addr));
	if(ret == -1)
	{
		perror("connect error");
		return -1;
	}
	printf("成功连接到服务器 : %s\n",inet_ntoa(addr.sin_addr));
	
	return client_socket;
}
 
//访问服务器 主界面
int Ask_server(int client_socket)
{
	char ch;
	int ret;
	while(1)
	{
		main_menu();
		printf("请输入您要做操作\n");
		scanf("%c",&ch);
		while(getchar() != '\n');
		switch(ch)
		{
			case '1':    //注册
				regis(client_socket);
				break;
			case '2':    //登录
				ret = entry(client_socket);
				if (ret == 1)
				{
					User_used(client_socket);    //调用函数表示用户界面
				}
				break;
			case '3':    //退出
				exit(0);
				break;
		}
	}
}
 
//********************************界面*******************************
 
//客户端主界面
void main_menu(void)
{
	system("clear");
    printf("\n\n");
	printf("=========================================\n");
    printf("||         🌟 欢迎来到聊天室 🌟          ||\n");
	printf("=========================================\n");
	printf("||  1. 新用户注册                       ||\n");
	printf("||  2. 老用户登录                       ||\n");
	printf("||  3. 退出聊天室                       ||\n");
	printf("=========================================\n");
	printf("\n");
}
 
//用户登录界面
void user_menu(void)
{
	system("clear");
	// 顶部显示用户信息，突出个性
    printf("📌 登录账号：%s  |  个性签名：%s\n\n", myname, signname);
	printf("\n\n\n\n\n\n\n");
	printf("=========================================\n");
    printf("||         🎉 聊天室 功能区         ||\n");
    printf("=========================================\n");
    printf("||  1. 群聊喊话    2. 私聊密语          ||\n");
    printf("||  3. 退出登录    4. 聊天记录          ||\n");
    printf("||  5. 在线列表    6. 修改签名          ||\n");
    printf("||  7. 密码修改    8. 文件传输          ||\n");
    printf("=========================================\n");
    printf("\n");
}
 
//********************************主界面功能*************************
//注册账号
void regis(int client_socket)
{
	Msg msg;
	msg.cmd = 1;
	printf("\n📝 新用户注册中心\n");
    printf("👉 注册中 ：请设置账号名：");
	scanf("%s",msg.fromname);
	while(getchar() != '\n');
	printf("👉 注册中 ：请设置密码：");
	scanf("%s",msg.password);
	while(getchar() != '\n');

	// 发送注册信息并等待响应
	write(client_socket, &msg, sizeof(msg));
	read(client_socket, &msg, sizeof(msg));

	if(msg.cmd == 1001)
        printf("🎉 注册成功！即将返回主菜单～\n");
    else if(msg.cmd == -1)
        printf("😱 用户名已被占用！换个酷点的名字吧～\n");
    else
        printf("😥 系统繁忙，请稍后再试～\n");
    
    sleep(2);
}
 
//登录账号
int entry(int client_socket)
{
	Msg msg;
	msg.cmd = 2;//登陆指令
	int i_password=0;
	char *ch_password;//用于暂存密码
	
	printf("登录,请输入账号名: ");
	scanf("%s",msg.fromname);
	while(getchar() != '\n');
	
	printf("登录,请输入密码: ");

	/*
	//ch_password=getchar();		//读取字符不显示
	//putchar('*');
	//while(ch_password= '\n')
	{
		//msg.password[++i_password]=ch_password;
		//ch_password=getchar();		//读取字符不显示
		//system("stty -echo");
		//putchar('*');
   	 ch_password=getpass("Input a password");
	 strcpy(msg.password,ch_password);
		
	}
	*/

	handle_password(msg.password);//隐藏输入

	//scanf("%s",msg.password);
	//while(getchar() != '\n');

	printf("\n");

	// 发送登录信息并等待响应
	write(client_socket, &msg, sizeof(msg));
	
	read(client_socket, &msg, sizeof(msg));
	if(msg.cmd == -1)
    {
        printf("😕 登录失败，该用户不存在哦～\n");
        sleep(2);
        return -1;
    }
    else if(msg.cmd == -2)
    {
        printf("😣 密码错误！再仔细想想～\n");
        sleep(2);
        return -2;
    }
    else if(msg.cmd == 1002)
    {
        printf("🚀 登录成功！正在进入聊天室...\n");
        strcpy(myname, msg.fromname);      // 保存当前用户名
        strcpy(signname, msg.signname);    // 保存个性签名
        sleep(2);
        return 1;
    }
}
 
//********************************用户界面功能***********************
 
// 用户功能入口：创建消息接收线程，循环处理功能选择
void User_used(int client_socket)
{
    // 读写分离：单独线程接收消息，避免阻塞
    pthread_t read_id;
    pthread_create(&read_id, NULL, readMsg, (void*)(intptr_t)client_socket);
    pthread_detach(read_id);   // 线程分离，自动回收资源
    
    char ch;
    int keep_login = 1;  // 登录状态标记（1=在线，0=退出）
    while(keep_login)
    {
        user_menu();
        printf("👉 请输入功能编号（1-8）：");
        scanf("%c",&ch);
        while(getchar() != '\n');  // 清空输入缓存
        
        switch(ch)
        {
            case '1': chat_all(client_socket);    break;  // 群聊
            case '2': chat_one(client_socket);    break;  // 私聊
            case '3': entry_out(client_socket);   keep_login = 0; break;  // 退出登录
            case '4': look_chat();                break;  // 查看聊天记录
            case '5': see_now_time(client_socket);break;  // 显示在线人员
            case '6': revise_sign(client_socket); break;  // 修改个性签名
            case '7': revise_password(client_socket); break;  // 修改密码
            case '8': transfer_file(client_socket);break;  // 传输文件
            case 'y': transfer_file_y(client_socket);break;  // 接受文件
            case 'n': transfer_file_n(client_socket);break;  // 拒绝文件
            default:
                printf("❌ 输入错误！请重新选择～\n");
                sleep(1);
        }
    }
}
 
// 消息接收线程：实时处理服务器推送的消息（群聊/私聊/文件通知等）
void * readMsg (void *v)
{
    int client_socket = (int)v;
    Msg buf;
    while(1)
    {
        bzero(&buf, sizeof(buf));
        int ret = read(client_socket, &buf, sizeof(Msg));
        if(ret == -1)
        {
            perror("⚠️  消息读取失败");
            break;
        }
        
        // 根据消息指令分类处理
        switch(buf.cmd)
        {
            case 3:   // 群聊消息
                expression(buf.fromname, buf.msg);
                printf("\n📢 群聊消息：%s\n", buf.msg);
                save_Chat(&buf);    // 保存聊天记录
                break;
            case 4:   // 私聊消息
                expression(buf.fromname, buf.msg);
                printf("\n💬 私聊消息【来自%s】：%s\n", buf.fromname, buf.msg);
                save_Chat(&buf);    // 保存聊天记录
                break;
            case -3:  // 私聊失败
                printf("\n❌ 私聊失败：对方不在线或不存在～\n");
                break;
            case 5 :  // 他人退出登录
                printf("\n👋 通知：%s 已下线～\n", buf.fromname);
                sleep(1);
                pthread_exit(NULL);    // 自身退出时终止线程
                break;
            case 6 :   // 在线人员列表
                printf("\n👥 当前在线小伙伴：\n%s\n", buf.msg);
                break;
            case 7 :  // 修改个性签名成功
                strcpy(signname, buf.signname);
                printf("\n🎉 个性签名修改成功！\n");
                break;
            case -7 :  // 修改个性签名失败
                printf("\n❌ 签名修改失败，请重试～\n");
                break;
            case 8 	:   // 修改密码成功
                printf("\n🎉 密码修改成功！下次登录请用新密码～\n");
                break;
            case -8 : 	// 修改密码失败
                printf("\n❌ 密码修改失败，请重试～\n");
                break;
            case 9  :   // 收到文件请求
                system("clear");
                printf("📁 文件请求：%s 向你发送《%s》，接受吗？(y/n)\n", buf.fromname, buf.signname);
                strcpy(mylocalname, buf.fromname);   // 记录文件发送方
                sleep(1);
                break;
            case -9 :   // 文件发送失败（对方不存在/离线）
                printf("\n❌ 文件发送失败：对方不在线或不存在～\n");
                break;
            case 10 :   // 对方接受文件，开始传输
                start_transfer_file(client_socket);
                break;
            case -10 :  // 对方拒绝文件
                printf("\n❌ 文件发送失败：对方拒绝接受～\n");
                break;
            case 11 :   // 接收文件数据
                save_transfer_file(&buf);
                break;
            default: break;
        }
    }
}
 
// 群聊功能：向所有在线成员发送消息
void chat_all(int client_socket)
{
    Msg msg = {.cmd = 3};  // 群聊指令
    strcpy(msg.fromname, myname);
    strcpy(msg.localname, "All");  // 群聊标识（发给所有人）
    
    printf("\n📢 群聊模式（输入表情指令更有趣！如/xl=笑脸）\n");
    printf("👉 请输入群聊内容：");
    scanf("%[^\n]", msg.msg);  // 支持含空格的消息
    while(getchar() != '\n');
    
    write(client_socket, &msg, sizeof(Msg));
    printf("✅ 消息已发送！2秒后返回菜单～\n");
    sleep(2);
}
 
// 私聊功能：向指定成员发送消息
void chat_one(int client_socket)
{
    Msg msg = {.cmd = 4};  // 私聊指令
    printf("\n💬 私聊模式\n");
    
    printf("👉 请输入聊天对象的账号名：");
    scanf("%s", msg.localname);
    while(getchar() != '\n');
    
    printf("👉 请输入私聊内容：");
    scanf("%[^\n]", msg.msg);  // 支持含空格的消息
    while(getchar() != '\n');
    
    strcpy(msg.fromname, myname);
    write(client_socket, &msg, sizeof(Msg));
    save_Chat(&msg);    // 保存私聊记录
    
    printf("✅ 私聊消息已发送！2秒后返回菜单～\n");
    sleep(2);
}
 
// 退出登录：通知服务器并结束当前登录状态
void entry_out(int client_socket)
{
    Msg msg = {.cmd = 5};  // 退出指令
    strcpy(msg.fromname, myname);
    write(client_socket, &msg, sizeof(Msg));
    printf("👋 正在退出登录...\n");
    sleep(1);
}
 
// 查看聊天记录：调用记录查询函数
void look_chat(void)
{
    Msg msg;
    strcpy(msg.fromname, myname);
    printf("\n📜 聊天记录（按任意键返回菜单）\n");
    see_chat(&msg);
    getchar();  // 等待用户确认（避免直接返回）
}
 
// 显示在线人员：请求服务器返回当前在线列表
void see_now_time(int client_socket)
{
    Msg msg = {.cmd = 6};  // 在线列表指令
    strcpy(msg.fromname, myname);
    write(client_socket, &msg, sizeof(Msg));
    
    printf("🔍 正在获取在线人员列表...\n");
    sleep(2);
}
 
// 修改个性签名：更新个人签名并同步到服务器
void revise_sign(int client_socket)
{
    Msg msg = {.cmd = 7};  // 修改签名指令
    printf("\n✏️  修改个性签名\n");
    
    printf("👉 请输入新的个性签名：");
    scanf("%[^\n]", msg.signname);  // 支持含空格的签名
    while(getchar() != '\n');
    
    strcpy(msg.fromname, myname);
    write(client_socket, &msg, sizeof(Msg));
    
    printf("🔄 正在更新签名...\n");
    sleep(2);
}
 
// 修改密码：更新账号密码并同步到服务器
void revise_password(int client_socket)
{
    Msg msg = {.cmd = 8};  // 修改密码指令
    printf("\n🔒 修改密码\n");
    
    printf("👉 请输入新密码（最长16位）：");
    handle_password(msg.password);  // 密码隐藏输入
    printf("\n");
    
    strcpy(msg.fromname, myname);
    write(client_socket, &msg, sizeof(Msg));
    
    printf("🔄 正在更新密码...\n");
    sleep(2);
}
 
// 传输文件：发起文件发送请求（指定接收方和文件）
void transfer_file(int client_socket)
{
    Msg msg = {.cmd = 9};  // 文件请求指令
    printf("\n📤 文件传输\n");
    
    printf("👉 请输入接收方账号名：");
    scanf("%s", msg.localname);
    while(getchar() != '\n');
    
    printf("👉 请输入本地文件名（含路径）：");
    scanf("%s", msg.signname);
    while(getchar() != '\n');
    
    strcpy(msg.fromname, myname);
    write(client_socket, &msg, sizeof(Msg));
    
    printf("⌛ 等待对方接受...\n");
    // 保存文件名和接收方（后续传输用）
    strcpy(fsignname, msg.signname);
    strcpy(mylocalname, msg.localname);
    
    sleep(2);
}
 
// 接受文件：向服务器反馈"同意接收"
void transfer_file_y(int client_socket)
{
    Msg msg = {.cmd = 10};  // 同意接收指令
    strcpy(msg.fromname, myname);
    strcpy(msg.localname, mylocalname);
    strcpy(mylocalname, "\0");  // 清空缓存（避免重复触发）
    
    write(client_socket, &msg, sizeof(Msg));
    printf("✅ 已同意接收，正在准备接收文件...\n");
}
 
// 拒绝文件：向服务器反馈"拒绝接收"
void transfer_file_n(int client_socket)
{
    Msg msg = {.cmd = -10};  // 拒绝接收指令
    strcpy(msg.fromname, myname);
    strcpy(msg.localname, mylocalname);
    strcpy(mylocalname, "\0");  // 清空缓存（避免重复触发）
    
    write(client_socket, &msg, sizeof(Msg));
    printf("❌ 已拒绝接收文件～\n");
    sleep(1);
}
 
// 发起文件传输：读取本地文件并发送给服务器
void start_transfer_file(int client_socket)
{
    Msg msg = {.cmd = 11};  // 文件传输指令
    strcpy(msg.fromname, myname);
    strcpy(msg.signname, fsignname);
    strcpy(msg.localname, mylocalname);
    
    // 打开本地文件（只读）
    int fd = open(msg.signname, O_RDONLY);
    if(fd == -1)
    {
        perror("⚠️  文件打开失败");
        printf("❌ 文件传输取消～\n");
        return;
    }
    
    int ret = 0;
    printf("📤 正在传输文件《%s》...\n", msg.signname);
    // 循环读取文件内容并发送
    while((ret = read(fd, msg.msg, SIZE)) > 0)
    {
        if(ret == -1)
        {
            perror("⚠️  文件读取失败");
            break;
        }
        msg.num = ret;  // 记录当前传输字节数
        write(client_socket, &msg, sizeof(Msg));
        usleep(10000);  // 减缓传输速度，避免数据拥堵
    }
    
    printf("🎉 文件《%s》传输完成！\n", msg.signname);
    // 清空缓存（避免重复传输）
    strcpy(fsignname, "\0");
    strcpy(mylocalname, "\0");
    close(fd);  // 关闭文件描述符
    sleep(2);
}
 
// 接收文件：将服务器发送的文件数据写入本地
void save_transfer_file(Msg * buf)
{
    // 打开/创建本地文件（只写+创建+追加）
    int fd = open(buf->signname, O_WRONLY | O_CREAT | O_APPEND, 0777);
    write(fd, buf->msg, buf->num);  // 写入文件数据
    
    // 若当前字节数小于缓冲区大小，说明文件传输完成
    if(buf->num != SIZE)
    {
        printf("📥 文件《%s》接收完成！\n", buf->signname);
    }
    close(fd);  // 关闭文件描述符
}
 
// 主函数：程序入口（连接服务器→进入主界面）
int main()
{
    int client_socket = Connect_Server();
    if(client_socket != -1)  // 连接成功才进入主界面
    {
        Ask_server(client_socket);
        close(client_socket);  // 退出时关闭socket
    }
    return 0;
}
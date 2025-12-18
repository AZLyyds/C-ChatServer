# C-ChatServer
这个项目是基于 muduo 的集群聊天系统：用 Nginx 做 TCP 负载均衡分发连接，靠 Redis 发布订阅实现跨服务器消息互通，搭配 MySQL 存用户 / 离线消息；采用主从 Reactor 模型撑万级并发，客户端支持自动重连

# 景区路径规划系统

基于 C 语言邻接表实现的景区管理与路径规划程序。

功能：景点和道路的增删改查、DFS/BFS 遍历、Dijkstra 单源最短路径、Floyd 全源最短路径、Prim 最小生成树和数据本地持久化。

在项目根目录执行：

优先双击或在 CMD 中执行 `build.bat` 编译，再执行 `run.bat` 启动。两个脚本会将控制台和 GCC 源文件/执行字符集固定为 UTF-8，避免中文乱码。

也可在 PowerShell 中执行：

```powershell
.\build.bat
.\run.bat
```

程序数据保存于 `data/scenic_data.txt`；首次运行会自动创建实训方案中的 8 个景点、9 条道路示例数据。菜单 12 可随时恢复该数据。

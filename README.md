# 408 数据结构 C++ 教程

在线阅读：[billma.top/408-data-structures/](https://billma.top/408-data-structures/)。网站使用 Hexo，部署到同一 GitHub 账号下的项目 Pages 路径。个人博客可从网站顶部返回。

全套包括 19 章、图表和 17 份已验证的 C++17 程序。课件来源保留名称与 PDF 页序。讲义和代码的补充、修正及测试范围见第 18 章。

- [完整 Markdown](source/downloads/markdown/full-guide.md)
- [分章 Markdown](source/downloads/markdown)
- [C++ 源码](source/downloads/code)

使用 Node.js 22 或更高版本在本地构建。

```sh
npm ci
npm run build
npm run check
```

修改章节时先编辑 `source/downloads/markdown/` 中对应的分章文件。`npm run build` 会更新完整 Markdown 和分章目录，并把 Hexo 网站写入 `public/`。提交更新后的 Markdown 后，向 `main` 推送即可触发 GitHub Pages 工作流。

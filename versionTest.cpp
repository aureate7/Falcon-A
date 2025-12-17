#include<iostream>

int main(){
    std::cout << __cplusplus <<std::endl;

    return 0;

    /*
    199711      cpp98
    201103      cpp11
    201402      cpp14
    201703      cpp17  
    202002      cpp20
    202100      cpp23

    本项目至少要cpp17,更改方法：command+shift+p打开cpp设置
    然后cpp_standard改为c++17或以上版本即可

    若有code_runner扩展插件，则以上修改不会生效，解决方法如下：
    打开code_runner扩展设置，找到 Code-runner: Executor Map ，点击在settings.json中设置，然后找到cpp这一行配置，再找到cpp这一行配置中的"g++",在之后加上" -std=c++17 "即可

    若使用c/c++ compile run扩展插件，则点开其扩展设置并找到Cpp-flags，最后在参数设置栏加上 -std=c++17 即可
    */
}
@echo off

@REM 可执行文件（Hex）文件名
set BIN_NAME=MCI2_MasterMcu

@REM 可执行文件（Hex）文件路径
set BIN_PATH=.\Objects

@REM 定制Hex输出路径
set OUTPUT_PATH=.\Output

@REM 软件版本文件路径
set VERSION_FILE_PATH=.\App\variables.h

@REM 软件版本字符串的格式
set SOFTWARE_VERSION="#define MCI2_MasterMCU_Version"

@REM 获取系统日期和时间
set YEAR=%DATE:~2,2%
set MONTH=%DATE:~5,2%
set DAY=%DATE:~8,2%
set HOUR=%TIME:~0,2%
set MINUTE=%TIME:~3,2%
set SECOND=%TIME:~6,2%
set CURRENT_DATE=%YEAR%%MONTH%%DAY%_%HOUR%%MINUTE%%SECOND%

@REM 获取软件版本  
for /f "tokens=3 delims= " %%i in ('findstr /C:%SOFTWARE_VERSION% %VERSION_FILE_PATH%') do (  
    set SW_Ver=%%i  
    echo SW_Ver=%SW_Ver%  
)  
set SW_Ver=%SW_Ver:~1,-1%  
echo SW_Ver (trimmed)=%SW_Ver% 

@REM 定制Hex文件名
set output_file_name=%BIN_NAME%_V%SW_Ver%_%CURRENT_DATE%

@REM 显示并复制Hex文件
echo "Output bin file: %OUTPUT_PATH%\%output_file_name%.bin"
copy %BIN_PATH%\%BIN_NAME%.hex %OUTPUT_PATH%\%output_file_name%.bin

exit
# Ghi cau hinh may dung de do (chay tu thu muc goc du an)
$cpu = (Get-CimInstance Win32_Processor).Name.Trim()
$os  = (Get-CimInstance Win32_OperatingSystem)
$ram = [math]::Round((Get-CimInstance Win32_ComputerSystem).TotalPhysicalMemory / 1GB)
$gxx = (& g++ --version | Select-Object -First 1)
$lines = @(
  "CPU: $cpu",
  "RAM: $ram GB",
  "He dieu hanh: $($os.Caption) $($os.Version)",
  "Trinh bien dich: $gxx",
  "Co bien dich: -O2 -std=c++17 -static -Wl,--stack,536870912"
)
[IO.File]::WriteAllLines("results\config-may.txt", $lines)

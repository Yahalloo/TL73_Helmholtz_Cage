param([string]$dir,[string]$filter="*.asc",[int]$par=5)
$lt="%LOCALAPPDATA%\Programs\ADI\LTspice\LTspice.exe"
$files=Get-ChildItem $dir -Filter $filter
foreach($f in $files){ if($f.Extension -eq ".asc"){ Start-Process $lt -ArgumentList "-netlist","`"$($f.FullName)`"" -Wait } }
$procs=@()
foreach($f in $files){
  $net=[IO.Path]::ChangeExtension($f.FullName,".net"); if($f.Extension -eq ".cir"){$net=$f.FullName}
  while(($procs | Where-Object { -not $_.HasExited }).Count -ge $par){ Start-Sleep -Milliseconds 500 }
  $procs+=Start-Process $lt -ArgumentList "-b","`"$net`"" -PassThru
}
$procs | ForEach-Object { $_.WaitForExit() }
"done $($files.Count)"

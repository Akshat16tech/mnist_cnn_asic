param([string]$Flag, [string]$Log)
$sig = '[DllImport("kernel32.dll")] public static extern uint SetThreadExecutionState(uint esFlags);'
$k = Add-Type -MemberDefinition $sig -Name KeepAwake -Namespace Win32 -PassThru
$prev = $k::SetThreadExecutionState([uint32]2147483649)
Add-Content -Path $Log -Value ((Get-Date -Format s) + " keep-awake ON (ES_CONTINUOUS|ES_SYSTEM_REQUIRED); previous state " + $prev + " (0 means the call failed)")
while (Test-Path $Flag) { Start-Sleep -Seconds 20 }
$null = $k::SetThreadExecutionState([uint32]2147483648)
Add-Content -Path $Log -Value ((Get-Date -Format s) + " flag removed; keep-awake OFF")

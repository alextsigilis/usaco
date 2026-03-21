/*
ID: alextsi2
TASK: skidesign 
LANG: C++14
*/
#include <iostream>
#include <fstream>
#include <vector>
#include <cstdint>
#include <algorithm>
#include <limits>

/* This is an interesting problem. 
 *
 * In any valid solution the difference between the highest and lowest hill will be at most 17.
 *
 * Let [L, L + 17] the minimizing interval.
 *
 * The cost of transforming` the original hills in order to lie in the interval is calculated 
 * by function `interval_cost`.
 *
 * To find the minimizing interval we search all of them
 *  [low, low + 17] -> [low + 1, low + 18] ... -> [high - 17, high]
 * and pick the one with the minimum cost
 */

constexpr uint32_t MAX_DIFF = 17;

int32_t square(uint32_t x)
{
    return x * x;
}

uint32_t cost(uint32_t l, uint32_t h, uint32_t e)
{
    if (e < l) return square(l - e);
    if (e > h) return square(h - e);
    return 0;
}

uint32_t interval_cost(uint32_t l, uint32_t h,
                       std::vector<uint32_t>::iterator b,
                       std::vector<uint32_t>::iterator e)
{
    uint32_t ic = 0;
    for (auto current = b; current != e; current++)
    {
        ic += cost(l, h, *current);
    }

    return ic;
}

uint32_t min_cost(std::vector<uint32_t>::iterator b,
                  std::vector<uint32_t>::iterator e,
                  uint32_t max_diff = MAX_DIFF)
{
    uint32_t low  = *std::min_element(b, e),
             high = *std::max_element(b, e),
             result = std::numeric_limits<uint32_t>::max();

    for (auto c = low; c + max_diff <= high; c++)
    {
        uint32_t tmp = interval_cost(c, c + max_diff, b, e);
        result = (tmp < result) ? tmp : result;
    }

    return result;
}

int main()
{
    /* Define variables */

    uint32_t N;
    std::ifstream fin("skidesign.in");
    std::ofstream fout("skidesign.out");
    std::vector<uint32_t> elevations;
    
    /* Read input data */
    
    fin >> N;
	for (int i = 0; i < N; i++)
	{
        int tmp; fin >> tmp;
        elevations.push_back(tmp);
	}

    /* Calculate minimum cost */

    auto result = min_cost(elevations.begin(), elevations.end());

    /* Write out result */
    std::cout << result;
    fout << result << std::endl;
    return 0;
}
--- Startup times for process: Primary (or UI client) ---

times in msec
 clock   self+sourced   self:  sourced script
 clock   elapsed:              other lines

000.001  000.001: --- NVIM STARTING ---
000.215  000.214: event init
000.349  000.134: early init
000.569  000.220: locale set
000.690  000.121: init first window
001.419  000.728: inits 1
001.426  000.008: window checked
001.446  000.020: parsing arguments
002.014  000.041  000.041: require('vim.shared')
002.129  000.062  000.062: require('vim.inspect')
002.195  000.056  000.056: require('vim._options')
002.200  000.182  000.065: require('vim._editor')
002.201  000.247  000.024: require('vim._init_packages')
002.203  000.509: init lua interpreter
005.497  003.294: nvim_ui_attach
006.170  000.673: nvim_set_client_info
006.174  000.004: --- NVIM STARTED ---

--- Startup times for process: Embedded ---

times in msec
 clock   self+sourced   self:  sourced script
 clock   elapsed:              other lines

000.001  000.001: --- NVIM STARTING ---
000.151  000.150: event init
000.264  000.113: early init
000.630  000.366: locale set
000.677  000.048: init first window
001.153  000.475: inits 1
001.171  000.018: window checked
001.175  000.004: parsing arguments
002.051  000.076  000.076: require('vim.shared')
002.187  000.058  000.058: require('vim.inspect')
002.251  000.052  000.052: require('vim._options')
002.256  000.200  000.091: require('vim._editor')
002.258  000.341  000.066: require('vim._init_packages')
002.260  000.744: init lua interpreter
002.371  000.111: expanding arguments
002.416  000.045: inits 2
002.873  000.457: init highlight
002.875  000.003: waiting for UI
003.156  000.281: done waiting for UI
003.163  000.007: clear screen
003.477  000.046  000.046: require('vim.keymap')
004.629  000.175  000.175: sourcing nvim_exec2()
006.540  001.782  001.782: require('vim.termcap')
006.578  000.017  000.017: require('vim.text')
030.023  026.856  024.836: require('vim._defaults')
030.035  000.015: init default mappings & autocommands
030.357  000.125  000.125: sourcing /snap/nvim/4611/usr/share/nvim/runtime/ftplugin.vim
030.561  000.052  000.052: sourcing /snap/nvim/4611/usr/share/nvim/runtime/indent.vim
033.674  001.972  001.972: sourcing /snap/nvim/4611/usr/share/nvim/runtime/colors/vim.lua
034.117  002.618  000.646: sourcing /snap/nvim/4611/usr/share/nvim/runtime/colors/unokai.vim
034.148  003.355  000.736: sourcing /home/sted/.config/nvim/init.lua
034.160  000.594: sourcing vimrc file(s)
034.599  000.029  000.029: sourcing nvim_exec2() called at /snap/nvim/4611/usr/share/nvim/runtime/filetype.lua:0
034.604  000.303  000.274: sourcing /snap/nvim/4611/usr/share/nvim/runtime/filetype.lua
035.139  000.081  000.081: sourcing /snap/nvim/4611/usr/share/nvim/runtime/syntax/synload.vim
035.304  000.478  000.397: sourcing /snap/nvim/4611/usr/share/nvim/runtime/syntax/syntax.vim
037.604  000.189  000.189: sourcing /snap/nvim/4611/usr/share/nvim/runtime/plugin/gzip.vim
040.534  000.261  000.261: sourcing /snap/nvim/4611/usr/share/nvim/runtime/pack/dist/opt/matchit/plugin/matchit.vim
040.617  002.833  002.572: sourcing /snap/nvim/4611/usr/share/nvim/runtime/plugin/matchit.vim
040.880  000.141  000.141: sourcing /snap/nvim/4611/usr/share/nvim/runtime/plugin/matchparen.vim
043.254  000.261  000.261: sourcing /snap/nvim/4611/usr/share/nvim/runtime/pack/dist/opt/netrw/plugin/netrwPlugin.vim
043.329  002.350  002.089: sourcing /snap/nvim/4611/usr/share/nvim/runtime/plugin/netrwPlugin.vim
043.725  000.231  000.231: sourcing /snap/nvim/4611/usr/share/nvim/runtime/plugin/rplugin.vim
043.986  000.048  000.048: sourcing /snap/nvim/4611/usr/share/nvim/runtime/plugin/shada.vim
044.217  000.025  000.025: sourcing /snap/nvim/4611/usr/share/nvim/runtime/plugin/spellfile.vim
044.627  000.094  000.094: sourcing /snap/nvim/4611/usr/share/nvim/runtime/plugin/tarPlugin.vim
044.893  000.039  000.039: sourcing /snap/nvim/4611/usr/share/nvim/runtime/plugin/tutor.vim
045.220  000.137  000.137: sourcing /snap/nvim/4611/usr/share/nvim/runtime/plugin/zipPlugin.vim
045.691  000.236  000.236: sourcing /snap/nvim/4611/usr/share/nvim/runtime/plugin/editorconfig.lua
046.170  000.270  000.270: sourcing /snap/nvim/4611/usr/share/nvim/runtime/plugin/man.lua
046.638  000.257  000.257: sourcing /snap/nvim/4611/usr/share/nvim/runtime/plugin/osc52.lua
047.089  000.237  000.237: sourcing /snap/nvim/4611/usr/share/nvim/runtime/plugin/tohtml.lua
047.133  005.104: loading rtp plugins
047.718  000.584: loading packages
049.161  001.443: loading after plugins
049.179  000.018: inits 3
050.977  001.798: reading ShaDa
051.192  000.215: opening buffers
051.220  000.028: BufEnter autocommands
051.222  000.002: editing files in windows
051.318  000.096: VimEnter autocommands
051.412  000.095: UIEnter autocommands
051.415  000.003: before starting main loop
051.868  000.453: first screen update
051.870  000.002: --- NVIM STARTED ---


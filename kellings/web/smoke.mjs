// MIT License - see LICENSE
//
// Opens the web build in headless Chrome, waits for Nt to draw the game into the canvas, clicks into the first level
// and saves the page to kellings-web.png. Fails if the canvas stays blank. Usage: node smoke.mjs http://localhost:8000/
import puppeteer from 'puppeteer-core';

const browser = await puppeteer.launch({
    executablePath: process.env.CHROME || '/usr/bin/google-chrome',
    args: ['--no-sandbox', '--autoplay-policy=no-user-gesture-required'],
});
const page = await browser.newPage();
await page.setViewport({width: 1100, height: 900, deviceScaleFactor: 1});
const errors = [];
page.on('pageerror', e => errors.push(e.message));
page.on('console', m => console.log('page:', m.text()));
await page.goto(process.argv[2]);
await page.waitForFunction(() => !document.getElementById('status'), {timeout: 60000});
// How many distinct colours the canvas shows: a drawn game has dozens, a blank canvas one.
const colours = () => page.evaluate(() => {
    const c = document.getElementById('game');
    const d = c.getContext('2d').getImageData(0, 0, c.width, c.height).data;
    const seen = new Set();
    for (let i = 0; i < d.length; i += 4 * 97) seen.add((d[i] << 16) | (d[i + 1] << 8) | d[i + 2]);
    return {size: seen.size, w: c.width, h: c.height};
});
await new Promise(r => setTimeout(r, 1500));
const title = await colours();
await page.keyboard.press('Enter');
await new Promise(r => setTimeout(r, 2500));
const level = await colours();
await page.screenshot({path: 'kellings-web.png'});
console.log('title screen colours', title, 'after Enter', level, 'errors', errors);
await browser.close();
process.exit(title.size > 8 && level.size > 8 && errors.length === 0 ? 0 : 1);

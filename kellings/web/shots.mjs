// MIT License - see LICENSE
// Scratch: takes screenshots of the web build in headless Chrome for review and prints them as base64.
import puppeteer from 'puppeteer-core';
import fs from 'fs';
const browser = await puppeteer.launch({executablePath: '/usr/bin/google-chrome', args: ['--no-sandbox']});
const page = await browser.newPage();
await page.setViewport({width: 1100, height: 950, deviceScaleFactor: 1});
await page.goto(process.argv[2]);
await page.waitForFunction(() => !document.getElementById('status'), {timeout: 60000});
const wait = ms => new Promise(r => setTimeout(r, ms));
const shot = async name => { await page.screenshot({path: name}); console.log('SHOT', name, fs.readFileSync(name).toString('base64')); };
await wait(2500); await shot('1-title.png');
await page.keyboard.press('Enter'); await wait(1500); await shot('2-after-enter.png');
await page.keyboard.press('Enter'); await wait(6000); await shot('3-playing.png');
const box = await (await page.$('#game')).boundingBox();
await page.keyboard.press('2'); await wait(300);
await page.mouse.move(box.x + box.width * 0.5, box.y + box.height * 0.35); await wait(4000); await shot('4-later.png');
await browser.close();

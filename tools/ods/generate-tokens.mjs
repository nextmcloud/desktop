
import fs from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
import { createRequire } from 'node:module';

const require = createRequire(import.meta.url);

const scriptDir = path.dirname(
    fileURLToPath(import.meta.url)
);

const inputFile = require.resolve(
    '@telekom-ods/design-tokens/design-tokens.json'
);

const packageDir = path.dirname(
    path.dirname(inputFile)
);

const outputDir = path.resolve(
    scriptDir,
    '../../theme/ods'
);

const readJson = file =>
    JSON.parse(fs.readFileSync(file, 'utf8'));

const tokens = readJson(inputFile);

const packageInfo = readJson(
    path.join(packageDir, 'package.json')
);

const requiredColors = [
    'coloursBasicBackground',
    'coloursBasicBackgroundSubtle',
    'coloursBasicBackgroundCard',
    'coloursBasicBackgroundCardSubtle',
    'coloursBasicText',
    'coloursBasicTextDominant',
    'coloursBasicTextRecessive',
    'coloursBasicTextLink',
    'coloursBasicAccent',
    'coloursBasicTextOnAccent',
    'coloursBasicAccentSecondary',
    'coloursBasicTextOnAccentSecondary',
    'coloursBasicStroke',
    'coloursBasicStrokeSubtle',
    'coloursInteractionStatesHoverAccentHover',
    'coloursInteractionStatesPressedAccentPressed',
    'coloursInteractionStatesFocusFocus'
];

function normalizeColor(value, tokenName) {
    if (typeof value !== 'string') {
        throw new Error(
            `Invalid color type: ${tokenName}`
        );
    }

    // Standard CSS RGB hex.
    if (/^#[0-9a-f]{6}$/i.test(value)) {
        return value.toUpperCase();
    }

    // CSS RRGGBBAA -> Qt AARRGGBB.
    if (/^#[0-9a-f]{8}$/i.test(value)) {
        const rgb = value.slice(1, 7);
        const alpha = value.slice(7, 9);

        return `#${alpha}${rgb}`.toUpperCase();
    }

    // CSS rgba(...) -> Qt #AARRGGBB.
    const rgba = value.match(
        /^rgba\(\s*(\d+)\s*,\s*(\d+)\s*,\s*(\d+)\s*,\s*(\d*\.?\d+)\s*\)$/i
    );

    if (rgba) {
        const [, r, g, b, a] = rgba;
        const channels = [r, g, b].map(Number);
        const alpha = Number(a);

        if (
            channels.some(v => v < 0 || v > 255) ||
            alpha < 0 ||
            alpha > 1
        ) {
            throw new Error(
                `Invalid RGBA color: ${tokenName}`
            );
        }

        const hex = v =>
            v.toString(16).padStart(2, '0');

        return (
            '#' +
            hex(Math.round(alpha * 255)) +
            channels.map(hex).join('')
        ).toUpperCase();
    }

    throw new Error(
        `Unsupported color: ${tokenName} = ${value}`
    );
}

function generatePalette(mode, scheme = 'neutral') {
    const source = tokens[mode]?.[scheme];

    if (!source) {
        throw new Error(
            `Missing palette: ${mode}/${scheme}`
        );
    }

    const palette = {};

    for (const [key, value] of Object.entries(source)) {
        if (key.startsWith('colours')) {
            palette[key] = normalizeColor(value, key);
        }
    }

    for (const key of requiredColors) {
        if (!(key in palette)) {
            throw new Error(
                `Missing required token: ${mode}/${key}`
            );
        }
    }

    return palette;
}

function generateFoundation() {
    const foundation = {};

    for (const [key, value] of Object.entries(tokens)) {
        if (
            /^(radius|strokes|spacing|sizing)/.test(key)
        ) {
            if (
                typeof value !== 'number' ||
                !Number.isFinite(value) ||
                value < 0
            ) {
                throw new Error(
                    `Invalid foundation token: ${key}`
                );
            }

            foundation[key] = value;
        }
    }

    if (Object.keys(foundation).length === 0) {
        throw new Error('No foundation tokens found');
    }

    return foundation;
}

function generateTypography() {
    const sourceFile = path.join(
        packageDir,
        'dist/chunks/typography-tokens.css'
    );

    const source = fs.readFileSync(sourceFile, 'utf8');
    const typography = {};

    const pattern =
        /--([\w-]+)-(font-weight|font-size|font-family|line-height|letter-spacing|text-decoration)\s*:\s*([^;]+);/g;

    for (const match of source.matchAll(pattern)) {
        const [, role, property, rawValue] = match;

        const value = rawValue.trim();

        typography[role] ??= {};

        switch (property) {
            case 'font-weight':
                typography[role].fontWeight = Number(value);
                break;

            case 'font-size':
                typography[role].fontSize = value;
                break;

            case 'font-family':
                typography[role].fontFamily =
                    value.replace(/^['"]|['"]$/g, '');
                break;

            case 'line-height':
                typography[role].lineHeight = Number(value);
                break;

            case 'letter-spacing':
                typography[role].letterSpacing = value;
                break;

            case 'text-decoration':
                typography[role].textDecoration = value;
                break;
        }
    }

    const requiredRoles = [
        'body-s-regular',
        'body-s-bold',
        'body-m-regular',
        'body-m-bold',
        'microcopy-regular',
        'microcopy-bold',
        'subtitle'
    ];

    for (const role of requiredRoles) {
        if (!typography[role]) {
            throw new Error(
                `Missing typography role: ${role}`
            );
        }
    }

    for (const [role, values] of Object.entries(typography)) {
        if (
            !Number.isFinite(values.fontWeight) ||
            !Number.isFinite(values.lineHeight) ||
            !values.fontFamily ||
            !values.fontSize ||
            values.letterSpacing === undefined ||
            !values.textDecoration
        ) {
            throw new Error(
                `Incomplete typography token: ${role}`
            );
        }
    }

    return typography;
}

function writeJson(fileName, data) {
    const sortedData = Object.fromEntries(
        Object.entries(data).sort(
            ([a], [b]) => a.localeCompare(b, 'en')
        )
    );

    const outputFile = path.join(outputDir, fileName);

    fs.writeFileSync(
        outputFile,
        JSON.stringify(sortedData, null, 2) + '\n'
    );

    console.log(
        `${fileName}: ${Object.keys(data).length} entries`
    );
}

// Validate all output before writing files.
const light = generatePalette('light');
const dark = generatePalette('dark');
const foundation = generateFoundation();
const typography = generateTypography();

fs.mkdirSync(outputDir, { recursive: true });

writeJson('light.json', light);
writeJson('dark.json', dark);
writeJson('foundation.json', foundation);
writeJson('typography.json', typography);

writeJson('metadata.json', {
    source: packageInfo.name,
    version: packageInfo.version,
    scheme: 'neutral',
    colorFormat: 'Qt RGB/ARGB hex'
});

fs.copyFileSync(
    path.join(packageDir, 'LICENSE'),
    path.join(outputDir, 'LICENSE')
);

console.log('\nODS token generation successful.');
console.log(`ODS version: ${packageInfo.version}`);
console.log(`Output: ${outputDir}`);
